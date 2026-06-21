// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureInventoryItemDefinition.h"
#include "Templates/SubclassOf.h"

#include "InventoryFragment_EquippableItem.generated.h"

class UNatureEquipmentDefinition;
class UObject;

UCLASS()
class UInventoryFragment_EquippableItem : public UNatureInventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category=Nature)
	TSubclassOf<UNatureEquipmentDefinition> EquipmentDefinition;
};
