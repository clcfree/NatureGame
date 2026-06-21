// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureExperienceManagerComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "NatureExperienceDefinition.h"
#include "NatureExperienceActionSet.h"
#include "NatureExperienceManager.h"
#include "GameFeaturesSubsystem.h"
#include "GameFeatureAction.h"
#include "GameFeaturesSubsystemSettings.h"
#include "TimerManager.h"
#include "Engine/StreamableManager.h"
#include "Nature/NatureLogChannels.h"
#include "Nature/System/NatureAssetManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureExperienceManagerComponent)

//@TODO: 异步加载 Experience 定义本身。
//@TODO: 显式处理失败状态，而不是通过 check() 中断。
//@TODO: 在合适的时机分阶段执行动作，而不是一次性全部执行。
//@TODO: 支持停用 Experience 并执行卸载动作。
//@TODO: 明确预加载资产在停用和清理阶段的处理方式。
//@TODO: 处理 Game Feature 停用；当前会让它们保持启用状态。
// 客户端在多个 Experience 间切换时，应比较依赖差异，只卸载不再需要的部分。
//@TODO: 同时支持内置插件和 URL 形式插件。

namespace NatureConsoleVariables
{
	static float ExperienceLoadRandomDelayMin = 0.0f;
	static FAutoConsoleVariableRef CVarExperienceLoadRandomDelayMin(
		TEXT("Nature.chaos.ExperienceDelayLoad.MinSecs"),
		ExperienceLoadRandomDelayMin,
		TEXT("This value (in seconds) will be added as a delay of load completion of the experience (along with the random value Nature.chaos.ExperienceDelayLoad.RandomSecs)"),
		ECVF_Default);

	static float ExperienceLoadRandomDelayRange = 0.0f;
	static FAutoConsoleVariableRef CVarExperienceLoadRandomDelayRange(
		TEXT("Nature.chaos.ExperienceDelayLoad.RandomSecs"),
		ExperienceLoadRandomDelayRange,
		TEXT("A random amount of time between 0 and this value (in seconds) will be added as a delay of load completion of the experience (along with the fixed value Nature.chaos.ExperienceDelayLoad.MinSecs)"),
		ECVF_Default);

	float GetExperienceLoadDelayDuration()
	{
		return FMath::Max(0.0f, ExperienceLoadRandomDelayMin + FMath::FRand() * ExperienceLoadRandomDelayRange);
	}
}

UNatureExperienceManagerComponent::UNatureExperienceManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureExperienceManagerComponent::SetCurrentExperience(const UNatureExperienceDefinition* ExperienceDefinition)
{
	CurrentExperience = ExperienceDefinition;
	StartExperienceLoad();
}

void UNatureExperienceManagerComponent::CallOrRegister_OnExperienceLoaded_HighPriority(FOnNatureExperienceLoaded::FDelegate&& Delegate)
{
	if (IsExperienceLoaded())
	{
		Delegate.Execute(CurrentExperience);
	}
	else
	{
		OnExperienceLoaded_HighPriority.Add(MoveTemp(Delegate));
	}
}

void UNatureExperienceManagerComponent::CallOrRegister_OnExperienceLoaded(FOnNatureExperienceLoaded::FDelegate&& Delegate)
{
	if (IsExperienceLoaded())
	{
		Delegate.Execute(CurrentExperience);
	}
	else
	{
		OnExperienceLoaded.Add(MoveTemp(Delegate));
	}
}

void UNatureExperienceManagerComponent::CallOrRegister_OnExperienceLoaded_LowPriority(FOnNatureExperienceLoaded::FDelegate&& Delegate)
{
	if (IsExperienceLoaded())
	{
		Delegate.Execute(CurrentExperience);
	}
	else
	{
		OnExperienceLoaded_LowPriority.Add(MoveTemp(Delegate));
	}
}

const UNatureExperienceDefinition* UNatureExperienceManagerComponent::GetCurrentExperienceChecked() const
{
	check(LoadState == ENatureExperienceLoadState::Loaded);
	check(CurrentExperience != nullptr);
	return CurrentExperience;
}

bool UNatureExperienceManagerComponent::IsExperienceLoaded() const
{
	return (LoadState == ENatureExperienceLoadState::Loaded) && (CurrentExperience != nullptr);
}

void UNatureExperienceManagerComponent::StartExperienceLoad()
{
	check(CurrentExperience != nullptr);
	check(LoadState == ENatureExperienceLoadState::Unloaded);

	LoadState = ENatureExperienceLoadState::Loading;

	UNatureAssetManager& AssetManager = UNatureAssetManager::Get();

	TSet<FPrimaryAssetId> BundleAssetList;
	TSet<FSoftObjectPath> RawAssetList;

	BundleAssetList.Add(CurrentExperience->GetPrimaryAssetId());
	for (const TObjectPtr<UNatureExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
		if (ActionSet != nullptr)
		{
			BundleAssetList.Add(ActionSet->GetPrimaryAssetId());
		}
	}

	// 加载与当前 Experience 关联的资产。

	TArray<FName> BundlesToLoad;
	BundlesToLoad.Add(FNatureBundles::Equipped);

	//@TODO: 将客户端和服务器的 Bundle 选择逻辑集中到 NatureAssetManager 中。
	const ENetMode OwnerNetMode = GetOwner()->GetNetMode();
	const bool bLoadClient = GIsEditor || (OwnerNetMode != NM_DedicatedServer);
	const bool bLoadServer = GIsEditor || (OwnerNetMode != NM_Client);
	if (bLoadClient)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateClient);
	}
	if (bLoadServer)
	{
		BundlesToLoad.Add(UGameFeaturesSubsystemSettings::LoadStateServer);
	}

	TSharedPtr<FStreamableHandle> BundleLoadHandle = nullptr;
	if (BundleAssetList.Num() > 0)
	{
		BundleLoadHandle = AssetManager.ChangeBundleStateForPrimaryAssets(BundleAssetList.Array(), BundlesToLoad, {}, false, FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority);
	}

	TSharedPtr<FStreamableHandle> RawLoadHandle = nullptr;
	if (RawAssetList.Num() > 0)
	{
		RawLoadHandle = AssetManager.LoadAssetList(RawAssetList.Array(), FStreamableDelegate(), FStreamableManager::AsyncLoadHighPriority, TEXT("StartExperienceLoad()"));
	}

	// 如果两类异步加载都在运行，则合并成一个等待句柄。
	TSharedPtr<FStreamableHandle> Handle = nullptr;
	if (BundleLoadHandle.IsValid() && RawLoadHandle.IsValid())
	{
		Handle = AssetManager.GetStreamableManager().CreateCombinedHandle({ BundleLoadHandle, RawLoadHandle });
	}
	else
	{
		Handle = BundleLoadHandle.IsValid() ? BundleLoadHandle : RawLoadHandle;
	}

	FStreamableDelegate OnAssetsLoadedDelegate = FStreamableDelegate::CreateUObject(this, &ThisClass::OnExperienceLoadComplete);
	if (!Handle.IsValid() || Handle->HasLoadCompleted())
	{
		// 资产已经加载完成，立即执行回调。
		FStreamableHandle::ExecuteDelegate(OnAssetsLoadedDelegate);
	}
	else
	{
		Handle->BindCompleteDelegate(OnAssetsLoadedDelegate);

		Handle->BindCancelDelegate(FStreamableDelegate::CreateLambda([OnAssetsLoadedDelegate]()
			{
				OnAssetsLoadedDelegate.ExecuteIfBound();
			}));
	}

	// 这组资产仅预加载，不阻塞 Experience 启动。
	TSet<FPrimaryAssetId> PreloadAssetList;
	//@TODO: 确定需要预加载但不阻塞流程的资产列表。
	if (PreloadAssetList.Num() > 0)
	{
		AssetManager.ChangeBundleStateForPrimaryAssets(PreloadAssetList.Array(), BundlesToLoad, {});
	}
}

void UNatureExperienceManagerComponent::OnExperienceLoadComplete()
{
	check(LoadState == ENatureExperienceLoadState::Loading);
	check(CurrentExperience != nullptr);

	UE_LOG(LogNatureExperience, Log, TEXT("EXPERIENCE: OnExperienceLoadComplete(CurrentExperience = %s, %s)"),
	*CurrentExperience->GetPrimaryAssetId().ToString(),
	*GetClientServerContextString(this));

	// 收集 Game Feature 插件 URL，并过滤重复项和无效映射。
	GameFeaturePluginURLs.Reset();

	auto CollectGameFeaturePluginURLs = [This=this](const UPrimaryDataAsset* Context, const TArray<FString>& FeaturePluginList)
	{
		for (const FString& PluginName : FeaturePluginList)
		{
			FString PluginURL;
			if (UGameFeaturesSubsystem::Get().GetPluginURLByName(PluginName, /*out*/ PluginURL))
			{
				This->GameFeaturePluginURLs.AddUnique(PluginURL);
			}
			else
			{
				ensureMsgf(false, TEXT("OnExperienceLoadComplete failed to find plugin URL from PluginName %s for experience %s - fix data, ignoring for this run"), *PluginName, *Context->GetPrimaryAssetId().ToString());
			}
		}
	};

	CollectGameFeaturePluginURLs(CurrentExperience, CurrentExperience->GameFeaturesToEnable);
	for (const TObjectPtr<UNatureExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
		if (ActionSet != nullptr)
		{
			CollectGameFeaturePluginURLs(ActionSet, ActionSet->GameFeaturesToEnable);
		}
	}

	// 加载并激活 Game Feature 插件。
	NumGameFeaturePluginsLoading = GameFeaturePluginURLs.Num();
	if (NumGameFeaturePluginsLoading > 0)
	{
		LoadState = ENatureExperienceLoadState::LoadingGameFeatures;
		for (const FString& PluginURL : GameFeaturePluginURLs)
		{
			UNatureExperienceManager::NotifyOfPluginActivation(PluginURL);
			UGameFeaturesSubsystem::Get().LoadAndActivateGameFeaturePlugin(PluginURL, FGameFeaturePluginLoadComplete::CreateUObject(this, &ThisClass::OnGameFeaturePluginLoadComplete));
		}
	}
	else
	{
		OnExperienceFullLoadCompleted();
	}
}

void UNatureExperienceManagerComponent::OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result)
{
	// 递减仍在加载中的插件数量。
	NumGameFeaturePluginsLoading--;

	if (NumGameFeaturePluginsLoading == 0)
	{
		OnExperienceFullLoadCompleted();
	}
}

void UNatureExperienceManagerComponent::OnExperienceFullLoadCompleted()
{
	check(LoadState != ENatureExperienceLoadState::Loaded);

	// 如果配置了测试延迟，则插入随机延迟。
	if (LoadState != ENatureExperienceLoadState::LoadingChaosTestingDelay)
	{
		const float DelaySecs = NatureConsoleVariables::GetExperienceLoadDelayDuration();
		if (DelaySecs > 0.0f)
		{
			FTimerHandle DummyHandle;

			LoadState = ENatureExperienceLoadState::LoadingChaosTestingDelay;
			GetWorld()->GetTimerManager().SetTimer(DummyHandle, this, &ThisClass::OnExperienceFullLoadCompleted, DelaySecs, /*bLooping=*/ false);

			return;
		}
	}

	LoadState = ENatureExperienceLoadState::ExecutingActions;

	// 执行 Experience 配置的动作。
	FGameFeatureActivatingContext Context;

	// 如果存在 WorldContext，则只应用到当前世界上下文。
	const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
	if (ExistingWorldContext)
	{
		Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
	}

	auto ActivateListOfActions = [&Context](const TArray<UGameFeatureAction*>& ActionList)
	{
		for (UGameFeatureAction* Action : ActionList)
		{
			if (Action != nullptr)
			{
				//@TODO: 这些接口不接收 World，在客户端/服务器 PIE 中可能存在问题。
				// 当前行为与 GameplayTags 等系统一致：加载和注册作用于整个进程，
				// 但真正应用到 Actor 的结果会限制在指定 World 中。
				Action->OnGameFeatureRegistering();
				Action->OnGameFeatureLoading();
				Action->OnGameFeatureActivating(Context);
			}
		}
	};

	ActivateListOfActions(CurrentExperience->Actions);
	for (const TObjectPtr<UNatureExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
	{
		if (ActionSet != nullptr)
		{
			ActivateListOfActions(ActionSet->Actions);
		}
	}

	LoadState = ENatureExperienceLoadState::Loaded;

	OnExperienceLoaded_HighPriority.Broadcast(CurrentExperience);
	OnExperienceLoaded_HighPriority.Clear();

	OnExperienceLoaded.Broadcast(CurrentExperience);
	OnExperienceLoaded.Clear();

	OnExperienceLoaded_LowPriority.Broadcast(CurrentExperience);
	OnExperienceLoaded_LowPriority.Clear();
}

void UNatureExperienceManagerComponent::OnActionDeactivationCompleted()
{
	check(IsInGameThread());
	++NumObservedPausers;

	if (NumObservedPausers == NumExpectedPausers)
	{
		OnAllActionsDeactivated();
	}
}

void UNatureExperienceManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// 停用当前 Experience 加载过的所有 Game Feature。
	//@TODO: 这里也应该按后进先出的顺序处理。
	for (const FString& PluginURL : GameFeaturePluginURLs)
	{
		if (UNatureExperienceManager::RequestToDeactivatePlugin(PluginURL))
		{
			UGameFeaturesSubsystem::Get().DeactivateGameFeaturePlugin(PluginURL);
		}
	}

	//@TODO: 同时正确处理部分加载完成的状态。
	if (LoadState == ENatureExperienceLoadState::Loaded)
	{
		LoadState = ENatureExperienceLoadState::Deactivating;

		// 防止某个 Pauser 注册后立即触发，导致过早完成状态切换。
		NumExpectedPausers = INDEX_NONE;
		NumObservedPausers = 0;

		// 停用并卸载 Experience 动作。
		FGameFeatureDeactivatingContext Context(TEXT(""), [this](FStringView) { this->OnActionDeactivationCompleted(); });

		const FWorldContext* ExistingWorldContext = GEngine->GetWorldContextFromWorld(GetWorld());
		if (ExistingWorldContext)
		{
			Context.SetRequiredWorldContextHandle(ExistingWorldContext->ContextHandle);
		}

		auto DeactivateListOfActions = [&Context](const TArray<UGameFeatureAction*>& ActionList)
		{
			for (UGameFeatureAction* Action : ActionList)
			{
				if (Action)
				{
					Action->OnGameFeatureDeactivating(Context);
					Action->OnGameFeatureUnregistering();
				}
			}
		};

		DeactivateListOfActions(CurrentExperience->Actions);
		for (const TObjectPtr<UNatureExperienceActionSet>& ActionSet : CurrentExperience->ActionSets)
		{
			if (ActionSet != nullptr)
			{
				DeactivateListOfActions(ActionSet->Actions);
			}
		}

		NumExpectedPausers = Context.GetNumPausers();

		if (NumExpectedPausers > 0)
		{
			UE_LOG(LogNatureExperience, Error, TEXT("Actions that have asynchronous deactivation aren't fully supported yet in Nature experiences"));
		}

		if (NumExpectedPausers == NumObservedPausers)
		{
			OnAllActionsDeactivated();
		}
	}
}

// bool UNatureExperienceManagerComponent::ShouldShowLoadingScreen(FString& OutReason) const
// {
// 	if (LoadState != ENatureExperienceLoadState::Loaded)
// 	{
// 		OutReason = TEXT("Experience still loading");
// 		return true;
// 	}
// 	else
// 	{
// 		return false;
// 	}
// }

void UNatureExperienceManagerComponent::OnAllActionsDeactivated()
{
	//@TODO: 当前实际上只执行了停用，还没有完整卸载。
	LoadState = ENatureExperienceLoadState::Unloaded;
	CurrentExperience = nullptr;
	//@TODO:	GEngine->ForceGarbageCollection(true);
}

