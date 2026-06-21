// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_BackroomInteractMaterial.h"
#include "NatureBackroomMaterialInteractable.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_BackroomInteractMaterial)

UNatureGameplayAbility_BackroomInteractMaterial::UNatureGameplayAbility_BackroomInteractMaterial(
	const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UNatureGameplayAbility_BackroomInteractMaterial::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	bool bAppliedMaterial = false;

	const ANatureBackroomMaterialInteractable* TargetActor = TriggerEventData
		? Cast<const ANatureBackroomMaterialInteractable>(TriggerEventData->Target.Get())
		: nullptr;

	if (ANatureBackroomMaterialInteractable* MutableTargetActor =
		const_cast<ANatureBackroomMaterialInteractable*>(TargetActor))
	{
		MutableTargetActor->ApplyInteractionMaterial();
		bAppliedMaterial = true;
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, !bAppliedMaterial);
}
