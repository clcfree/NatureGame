// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAnomalyManagerComponent.h"

#include "NatureAnomalyComponent.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAnomalyManagerComponent)

UNatureAnomalyManagerComponent::UNatureAnomalyManagerComponent()
{
	// 管理器只在注册/触发时工作，不需要 Tick。
	PrimaryComponentTick.bCanEverTick = false;
}

void UNatureAnomalyManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UNatureAnomalyManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 运行结束时清空注册表，避免跨关卡或销毁阶段保留旧引用。
	RegisteredAnomalies.Reset();
	RegisteredAnomaliesById.Reset();

	Super::EndPlay(EndPlayReason);
}

UNatureAnomalyManagerComponent* UNatureAnomalyManagerComponent::GetAnomalyManager(const UObject* WorldContextObject)
{
	const UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
	if (!World)
	{
		return nullptr;
	}

	// 推荐把管理器挂在 GameState 上，因此这里优先查找 GameState。
	if (AGameStateBase* GameState = World->GetGameState())
	{
		if (UNatureAnomalyManagerComponent* Manager = GameState->FindComponentByClass<UNatureAnomalyManagerComponent>())
		{
			return Manager;
		}
	}

	// 兜底遍历场景 Actor，允许管理器挂在普通 Actor 上使用。
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (UNatureAnomalyManagerComponent* Manager = It->FindComponentByClass<UNatureAnomalyManagerComponent>())
		{
			return Manager;
		}
	}

	return nullptr;
}

bool UNatureAnomalyManagerComponent::RegisterAnomaly(UNatureAnomalyComponent* AnomalyComponent)
{
	// 只允许注册有效组件，避免注册表里出现空项。
	if (!IsValid(AnomalyComponent))
	{
		return false;
	}

	// 同一个异常组件只保存一次，避免重复注册导致批量触发执行多次。
	if (!RegisteredAnomalies.ContainsByPredicate([AnomalyComponent](const TWeakObjectPtr<UNatureAnomalyComponent>& AnomalyPtr)
	{
		return AnomalyPtr.Get() == AnomalyComponent;
	}))
	{
		RegisteredAnomalies.Add(AnomalyComponent);
	}

	// 反向同步组件状态，让组件知道自己已经由哪个管理器托管。
	AnomalyComponent->SetRegisteredAnomalyManager(this);

	const FName AnomalyId = ResolveAnomalyId(AnomalyComponent);
	if (!AnomalyId.IsNone())
	{
		// ID 表用于快速精确查找；相同 ID 会以后注册的组件覆盖旧值。
		RegisteredAnomaliesById.Add(AnomalyId, AnomalyComponent);
	}

	return true;
}

void UNatureAnomalyManagerComponent::UnregisterAnomaly(UNatureAnomalyComponent* AnomalyComponent)
{
	if (!AnomalyComponent)
	{
		return;
	}

	// 移除目标组件，同时顺手清理已经失效的弱引用。
	RegisteredAnomalies.RemoveAll([AnomalyComponent](const TWeakObjectPtr<UNatureAnomalyComponent>& AnomalyPtr)
	{
		return !AnomalyPtr.IsValid() || AnomalyPtr.Get() == AnomalyComponent;
	});

	const FName AnomalyId = ResolveAnomalyId(AnomalyComponent);
	if (!AnomalyId.IsNone())
	{
		if (const TWeakObjectPtr<UNatureAnomalyComponent>* RegisteredPtr = RegisteredAnomaliesById.Find(AnomalyId))
		{
			// 只有 ID 表当前指向这个组件或失效引用时才移除，避免误删同 ID 后注册的组件。
			if (!RegisteredPtr->IsValid() || RegisteredPtr->Get() == AnomalyComponent)
			{
				RegisteredAnomaliesById.Remove(AnomalyId);
			}
		}
	}

	// 反向同步组件状态，表示它已经不再受当前管理器托管。
	AnomalyComponent->SetRegisteredAnomalyManager(nullptr);
}

UNatureAnomalyComponent* UNatureAnomalyManagerComponent::FindAnomalyById(FName AnomalyId) const
{
	// None 不是可查询 ID。
	if (AnomalyId.IsNone())
	{
		return nullptr;
	}

	// 弱引用可能已经失效，Get() 会在失效时返回 nullptr。
	const TWeakObjectPtr<UNatureAnomalyComponent>* AnomalyPtr = RegisteredAnomaliesById.Find(AnomalyId);
	return AnomalyPtr ? AnomalyPtr->Get() : nullptr;
}

TArray<UNatureAnomalyComponent*> UNatureAnomalyManagerComponent::FindAnomaliesByTag(FGameplayTag AnomalyTag) const
{
	TArray<UNatureAnomalyComponent*> Result;
	if (!AnomalyTag.IsValid())
	{
		return Result;
	}

	// 标签查询需要遍历注册列表，因为一个标签可能对应多个异常。
	for (const TWeakObjectPtr<UNatureAnomalyComponent>& AnomalyPtr : RegisteredAnomalies)
	{
		if (UNatureAnomalyComponent* AnomalyComponent = AnomalyPtr.Get())
		{
			if (AnomalyComponent->GetAnomalyTag() == AnomalyTag)
			{
				Result.Add(AnomalyComponent);
			}
		}
	}

	return Result;
}

bool UNatureAnomalyManagerComponent::TriggerAnomalyById(FName AnomalyId)
{
	// ID 查询只会命中一个异常组件。
	if (UNatureAnomalyComponent* AnomalyComponent = FindAnomalyById(AnomalyId))
	{
		return AnomalyComponent->TriggerBehaviors();
	}

	return false;
}

bool UNatureAnomalyManagerComponent::StopAnomalyById(FName AnomalyId)
{
	// ID 查询只会命中一个异常组件。
	if (UNatureAnomalyComponent* AnomalyComponent = FindAnomalyById(AnomalyId))
	{
		return AnomalyComponent->StopBehaviors();
	}

	return false;
}

bool UNatureAnomalyManagerComponent::TriggerAnomaliesByTag(FGameplayTag AnomalyTag)
{
	bool bTriggeredAny = false;
	// 同一异常标签可能命中多个组件，逐个触发并汇总结果。
	for (UNatureAnomalyComponent* AnomalyComponent : FindAnomaliesByTag(AnomalyTag))
	{
		bTriggeredAny |= AnomalyComponent->TriggerBehaviors();
	}

	return bTriggeredAny;
}

bool UNatureAnomalyManagerComponent::StopAnomaliesByTag(FGameplayTag AnomalyTag)
{
	bool bStoppedAny = false;
	// 同一异常标签可能命中多个组件，逐个停止并汇总结果。
	for (UNatureAnomalyComponent* AnomalyComponent : FindAnomaliesByTag(AnomalyTag))
	{
		bStoppedAny |= AnomalyComponent->StopBehaviors();
	}

	return bStoppedAny;
}

bool UNatureAnomalyManagerComponent::TriggerBehaviorsByTag(FGameplayTag BehaviorTag)
{
	// 行为标签无效时不做任何操作。
	if (!BehaviorTag.IsValid())
	{
		return false;
	}

	bool bTriggeredAny = false;
	// 跨所有异常组件查找匹配行为标签的行为。
	for (const TWeakObjectPtr<UNatureAnomalyComponent>& AnomalyPtr : RegisteredAnomalies)
	{
		if (UNatureAnomalyComponent* AnomalyComponent = AnomalyPtr.Get())
		{
			bTriggeredAny |= AnomalyComponent->TriggerBehaviorsByTag(BehaviorTag);
		}
	}

	return bTriggeredAny;
}

bool UNatureAnomalyManagerComponent::StopBehaviorsByTag(FGameplayTag BehaviorTag)
{
	// 行为标签无效时不做任何操作。
	if (!BehaviorTag.IsValid())
	{
		return false;
	}

	bool bStoppedAny = false;
	// 跨所有异常组件查找匹配行为标签的行为。
	for (const TWeakObjectPtr<UNatureAnomalyComponent>& AnomalyPtr : RegisteredAnomalies)
	{
		if (UNatureAnomalyComponent* AnomalyComponent = AnomalyPtr.Get())
		{
			bStoppedAny |= AnomalyComponent->StopBehaviorsByTag(BehaviorTag);
		}
	}

	return bStoppedAny;
}

FName UNatureAnomalyManagerComponent::ResolveAnomalyId(const UNatureAnomalyComponent* AnomalyComponent)
{
	return AnomalyComponent ? AnomalyComponent->GetAnomalyId() : NAME_None;
}
