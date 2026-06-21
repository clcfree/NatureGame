// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_Inspect.h"

#include "GameFramework/Pawn.h"
#include "Nature/Player/NaturePlayerController.h"
#include "NatureInspectionSystemComponent.h"

UNatureGameplayAbility_Inspect::UNatureGameplayAbility_Inspect(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UNatureGameplayAbility_Inspect::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	bool bStartedInspection = false;

	if (UNatureInspectionSystemComponent* InspectionSystem = ResolveInspectionSystemComponent())
	{
		// 交互激活时会通过 Target 传入当前聚焦的可交互 Actor。
		const AActor* TargetActor = TriggerEventData ? Cast<AActor>(TriggerEventData->Target.Get()) : nullptr;
		bStartedInspection = TargetActor ? InspectionSystem->StartInspectionFromActor(const_cast<AActor*>(TargetActor)) : false;
	}

	// 该 Ability 只负责桥接到检视系统，请求发出后立即结束。
	EndAbility(Handle, ActorInfo, ActivationInfo, true, !bStartedInspection);
}

UNatureInspectionSystemComponent* UNatureGameplayAbility_Inspect::ResolveInspectionSystemComponent() const
{
	// 优先使用 PlayerController 上的检视系统，确保 UI 和输入状态由本地玩家管理。
	if (ANaturePlayerController* PlayerController = GetNaturePlayerControllerFromActorInfo())
	{
		if (UNatureInspectionSystemComponent* InspectionSystem = PlayerController->FindComponentByClass<UNatureInspectionSystemComponent>())
		{
			return InspectionSystem;
		}

		if (APawn* ControlledPawn = PlayerController->GetPawn())
		{
			return ControlledPawn->FindComponentByClass<UNatureInspectionSystemComponent>();
		}
	}

	if (AActor* AvatarActor = GetAvatarActorFromActorInfo())
	{
		return AvatarActor->FindComponentByClass<UNatureInspectionSystemComponent>();
	}

	return nullptr;
}

