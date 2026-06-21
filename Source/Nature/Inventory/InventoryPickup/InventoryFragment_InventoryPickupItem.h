// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/Inventory/NatureInventoryItemDefinition.h"

#include "InventoryFragment_InventoryPickupItem.generated.h"

UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, BlueprintType)
class UInventoryFragment_InventoryPickupItem : public UNatureInventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 Width = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 Height = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	bool bCanRotate = true;

	FIntPoint GetFootprint(bool bRotated) const;
};
