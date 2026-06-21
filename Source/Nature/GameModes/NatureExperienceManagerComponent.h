// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/GameStateComponent.h"

#include "NatureExperienceManagerComponent.generated.h"

namespace UE::GameFeatures { struct FResult; }

class UNatureExperienceDefinition;

/** Experience 加载完成时触发的委托。 */
DECLARE_MULTICAST_DELEGATE_OneParam(FOnNatureExperienceLoaded, const UNatureExperienceDefinition* /*Experience*/);

/** 当前 Experience 的加载生命周期状态。 */
enum class ENatureExperienceLoadState
{
	/** 尚未加载任何 Experience。 */
	Unloaded,
	/** 正在加载 Experience 基础数据。 */
	Loading,
	/** 正在加载 Experience 依赖的 Game Feature 插件。 */
	LoadingGameFeatures,
	/** 正在执行用于混沌测试的加载延迟。 */
	LoadingChaosTestingDelay,
	/** 正在执行 Experience 配置的动作。 */
	ExecutingActions,
	/** Experience 已完整加载并可用于 gameplay。 */
	Loaded,
	/** 正在停用当前 Experience。 */
	Deactivating
};

UCLASS(MinimalAPI)
class UNatureExperienceManagerComponent final : public UGameStateComponent
{
	GENERATED_BODY()

public:

	/** 构造 Experience 管理组件并初始化加载状态。 */
	NATURE_API UNatureExperienceManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UActorComponent interface
	/** 组件结束播放时清理当前 Experience 相关动作和插件状态。 */
	NATURE_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End of UActorComponent interface

	// //~ILoadingProcessInterface interface
	// NATURE_API virtual bool ShouldShowLoadingScreen(FString& OutReason) const override;
	// //~End of ILoadingProcessInterface

	/** 尝试设置当前 Experience，可以是 UI Experience 或 gameplay Experience。 */
	NATURE_API void SetCurrentExperience(const UNatureExperienceDefinition* ExperienceDefinition);

	/** 注册高优先级 Experience 加载完成回调；若已加载完成则立即调用。 */
	NATURE_API void CallOrRegister_OnExperienceLoaded_HighPriority(FOnNatureExperienceLoaded::FDelegate&& Delegate);

	/** 注册普通优先级 Experience 加载完成回调；若已加载完成则立即调用。 */
	NATURE_API void CallOrRegister_OnExperienceLoaded(FOnNatureExperienceLoaded::FDelegate&& Delegate);

	/** 注册低优先级 Experience 加载完成回调；若已加载完成则立即调用。 */
	NATURE_API void CallOrRegister_OnExperienceLoaded_LowPriority(FOnNatureExperienceLoaded::FDelegate&& Delegate);

	/** 获取已完整加载的当前 Experience；如果调用过早会触发断言。 */
	NATURE_API const UNatureExperienceDefinition* GetCurrentExperienceChecked() const;

	/** 返回当前 Experience 是否已经完整加载。 */
	NATURE_API bool IsExperienceLoaded() const;

private:
	/** 开始异步加载当前设置的 Experience。 */
	void StartExperienceLoad();
	/** 处理 Experience 主资源加载完成。 */
	void OnExperienceLoadComplete();
	/** 处理单个 Game Feature 插件加载完成。 */
	void OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result);
	/** 在资源、插件、延迟和动作全部完成后收尾 Experience 加载流程。 */
	void OnExperienceFullLoadCompleted();

	/** 处理单个动作停用完成。 */
	void OnActionDeactivationCompleted();
	/** 处理所有动作停用完成。 */
	void OnAllActionsDeactivated();

private:
	/** 当前正在加载或已经生效的 Experience 定义。 */
	UPROPERTY()
	TObjectPtr<const UNatureExperienceDefinition> CurrentExperience;

	/** 当前 Experience 的加载或停用状态。 */
	ENatureExperienceLoadState LoadState = ENatureExperienceLoadState::Unloaded;

	/** 尚未完成加载的 Game Feature 插件数量。 */
	int32 NumGameFeaturePluginsLoading = 0;
	/** 当前 Experience 需要加载的 Game Feature 插件 URL 列表。 */
	TArray<FString> GameFeaturePluginURLs;

	/** 已观察到完成的加载暂停器数量。 */
	int32 NumObservedPausers = 0;
	/** 期望完成的加载暂停器数量。 */
	int32 NumExpectedPausers = 0;

	/**
	 * Experience 加载完成时最先触发的委托。
	 * 通常用于需要先于常规 gameplay 初始化的系统。
	 */
	FOnNatureExperienceLoaded OnExperienceLoaded_HighPriority;

	/** Experience 加载完成时触发的普通优先级委托。 */
	FOnNatureExperienceLoaded OnExperienceLoaded;

	/** Experience 加载完成时最后触发的低优先级委托。 */
	FOnNatureExperienceLoaded OnExperienceLoaded_LowPriority;
};
