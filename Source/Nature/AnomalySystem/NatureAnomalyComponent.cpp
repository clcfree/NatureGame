// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAnomalyComponent.h"

#include "NatureAnomalyBehavior.h"
#include "NatureAnomalyManagerComponent.h"
#include "Nature/GameModes/NatureExperienceManagerComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAnomalyComponent)

UNatureAnomalyComponent::UNatureAnomalyComponent()
{
	// 异常组件只响应外部触发，不需要每帧更新。
	PrimaryComponentTick.bCanEverTick = false;
}

void UNatureAnomalyComponent::BeginPlay()
{
	Super::BeginPlay();

	InitializeBehaviors();

	// 如果项目启用了 Experience 流程，等 Experience 加载完成后再注册。
	// 这样可以保证 GameState 和相关组件已经完成初始化。
	if (UWorld* World = GetWorld())
	{
		if (AGameStateBase* GameState = World->GetGameState())
		{
			if (UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>())
			{
				ExperienceComponent->CallOrRegister_OnExperienceLoaded(
					FOnNatureExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
				return;
			}
		}
	}

	// 没有 Experience 管理器时，直接走普通注册流程。
	RegisterWithAnomalyManager();
}

void UNatureAnomalyComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 组件销毁前主动反注册，避免管理器里留下失效弱引用。
	if (UNatureAnomalyManagerComponent* AnomalyManager = RegisteredAnomalyManager.Get())
	{
		AnomalyManager->UnregisterAnomaly(this);
	}
	RegisteredAnomalyManager.Reset();
	bRegisteredWithAnomalyManager = false;

	Super::EndPlay(EndPlayReason);
}

void UNatureAnomalyComponent::OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience)
{
	// Experience 已经准备好，此时再加入异常管理器。
	RegisterWithAnomalyManager();
}

void UNatureAnomalyComponent::SetRegisteredAnomalyManager(UNatureAnomalyManagerComponent* AnomalyManager)
{
	// 管理器是运行时对象，这里只保存弱引用并同步注册状态。
	RegisteredAnomalyManager = AnomalyManager;
	bRegisteredWithAnomalyManager = IsValid(AnomalyManager);
}

void UNatureAnomalyComponent::RegisterWithAnomalyManager()
{
	// 管理器负责去重和建立 ID 索引，组件这里只负责发起注册。
	if (UNatureAnomalyManagerComponent* AnomalyManager = UNatureAnomalyManagerComponent::GetAnomalyManager(this))
	{
		AnomalyManager->RegisterAnomaly(this);
	}
}

TArray<UNatureAnomalyBehavior*> UNatureAnomalyComponent::GetBehaviors() const
{
	TArray<UNatureAnomalyBehavior*> Result;
	Result.Reserve(Behaviors.Num());

	// 只返回当前仍有效的行为对象，避免蓝图拿到空对象。
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior))
		{
			Result.Add(Behavior);
		}
	}

	return Result;
}

bool UNatureAnomalyComponent::TriggerBehaviors()
{
	// 未注册的异常不允许被触发，避免绕过管理器生命周期。
	if (!bRegisteredWithAnomalyManager)
	{
		return false;
	}

	bool bTriggeredAny = false;
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior))
		{
			// 使用 |= 保留之前已经成功触发的结果。
			bTriggeredAny |= Behavior->TriggerAnomaly();
		}
	}

	return bTriggeredAny;
}

bool UNatureAnomalyComponent::StopBehaviors()
{
	// 未注册的异常不允许停止，和触发逻辑保持一致。
	if (!bRegisteredWithAnomalyManager)
	{
		return false;
	}

	bool bStoppedAny = false;
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior))
		{
			// 只要有一个行为成功停止，整体就返回 true。
			bStoppedAny |= Behavior->StopAnomaly();
		}
	}

	return bStoppedAny;
}

bool UNatureAnomalyComponent::TriggerBehaviorsByTag(FGameplayTag BehaviorTag)
{
	// 标签无效时直接失败，避免误触发所有行为。
	if (!bRegisteredWithAnomalyManager || !BehaviorTag.IsValid())
	{
		return false;
	}

	bool bTriggeredAny = false;
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior) && Behavior->GetAnomalyTag() == BehaviorTag)
		{
			bTriggeredAny |= Behavior->TriggerAnomaly();
		}
	}

	return bTriggeredAny;
}

bool UNatureAnomalyComponent::StopBehaviorsByTag(FGameplayTag BehaviorTag)
{
	// 标签无效时直接失败，避免误停止所有行为。
	if (!bRegisteredWithAnomalyManager || !BehaviorTag.IsValid())
	{
		return false;
	}

	bool bStoppedAny = false;
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior) && Behavior->GetAnomalyTag() == BehaviorTag)
		{
			bStoppedAny |= Behavior->StopAnomaly();
		}
	}

	return bStoppedAny;
}

void UNatureAnomalyComponent::InitializeBehaviors()
{
	// 行为是 Instanced UObject，需要显式告诉它属于哪个异常组件。
	for (UNatureAnomalyBehavior* Behavior : Behaviors)
	{
		if (IsValid(Behavior))
		{
			Behavior->InitializeAnomaly(this);
		}
	}
}
