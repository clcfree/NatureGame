// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Nature/Interaction/Item/NatureWorldCollectable.h"
#include "Nature/Inventory/IPickupable.h"

#include "NatureInventoryPickupItem.generated.h"

class UNatureInventoryPickupComponent;

UCLASS(Blueprintable)
class NATURE_API ANatureInventoryPickupItem : public ANatureWorldCollectable, public IPickupable
{
	GENERATED_BODY()

public:
	ANatureInventoryPickupItem();

	virtual FInventoryPickup GetPickupInventory() const override;

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool TryPickupIntoInventory(UNatureInventoryPickupComponent* InventoryComponent);

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	TSubclassOf<UNatureInventoryItemDefinition> GetItemDefinition() const { return PickupTemplate.ItemDef; }

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	int32 GetStackCount() const { return PickupTemplate.StackCount; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	TObjectPtr<UStaticMeshComponent> PickupMeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	FPickupTemplate PickupTemplate;

	UPROPERTY(Transient)
	bool bPickupConsumed = false;
};
