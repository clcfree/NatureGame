// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/AbilitySystem/Abilities/NatureGameplayAbility.h"

#include "NatureGameplayAbility_InventoryPickup.generated.h"

class ANatureInventoryPickupItem;
class UNatureInventoryPickupComponent;

UCLASS()
class NATURE_API UNatureGameplayAbility_InventoryPickup : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_InventoryPickup(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	UNatureInventoryPickupComponent* ResolveInventoryComponent() const;
};
