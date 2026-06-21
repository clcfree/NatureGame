// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/AbilitySystem/Abilities/NatureGameplayAbility.h"

#include "NatureGameplayAbility_BackroomInteractMaterial.generated.h"

UCLASS()
class NATURE_API UNatureGameplayAbility_BackroomInteractMaterial : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_BackroomInteractMaterial(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
