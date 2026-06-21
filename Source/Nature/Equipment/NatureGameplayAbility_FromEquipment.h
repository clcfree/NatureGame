// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/AbilitySystem/Abilities/NatureGameplayAbility.h"

#include "NatureGameplayAbility_FromEquipment.generated.h"

class UNatureEquipmentInstance;

/**
 * UNatureGameplayAbility_FromEquipment
 *
 * An ability granted by and associated with an equipment instance
 */
UCLASS()
class UNatureGameplayAbility_FromEquipment : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:

	UNatureGameplayAbility_FromEquipment(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category="Nature|Ability")
	UNatureEquipmentInstance* GetAssociatedEquipment() const;

	// UFUNCTION(BlueprintCallable, Category = "Nature|Ability")
	// UNatureInventoryItemInstance* GetAssociatedItem() const;

#if WITH_EDITOR
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif

};
