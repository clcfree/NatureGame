// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/Inventory/NatureInventoryManagerComponent.h"

#include "NatureInventoryPickupComponent.generated.h"

class UInventoryFragment_InventoryPickupItem;

USTRUCT(BlueprintType)
struct FNatureInventoryPickupPosition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 X = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 Y = 0;
};

USTRUCT(BlueprintType)
struct FNatureInventoryPickupSize
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 Width = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 Height = 1;
};

USTRUCT(BlueprintType)
struct FNatureInventoryPickupEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	TObjectPtr<UNatureInventoryItemInstance> Instance = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	FNatureInventoryPickupPosition Position;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	FNatureInventoryPickupSize Size;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	bool bRotated = false;
};

UCLASS(BlueprintType, ClassGroup=(Inventory), meta=(BlueprintSpawnableComponent))
class NATURE_API UNatureInventoryPickupComponent : public UNatureInventoryManagerComponent
{
	GENERATED_BODY()

public:
	UNatureInventoryPickupComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool ResizeBackpack(int32 NewWidth, int32 NewHeight);

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	FNatureInventoryPickupSize GetBackpackSize() const;

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	UNatureInventoryItemInstance* TryAddItemDefinitionToBackpack(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount = 1, bool bAllowRotation = true);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool TryAddItemDefinitionAtPosition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, FNatureInventoryPickupPosition Position, bool bRotated = false, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool TryAddItemInstanceToBackpack(UNatureInventoryItemInstance* ItemInstance, bool bAllowRotation = true);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool TryAddItemInstanceAtPosition(UNatureInventoryItemInstance* ItemInstance, FNatureInventoryPickupPosition Position, bool bRotated = false);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool MoveItemInBackpack(UNatureInventoryItemInstance* ItemInstance, FNatureInventoryPickupPosition NewPosition, bool bRotated);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool RotateItemInBackpack(UNatureInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	bool RemoveItemFromBackpack(UNatureInventoryItemInstance* ItemInstance, bool bRemoveFromInventory = true);

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	bool CanPlaceItemAt(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, FNatureInventoryPickupPosition Position, bool bRotated) const;

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	bool FindFirstAvailableSlot(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bAllowRotation, FNatureInventoryPickupPosition& OutPosition, bool& OutRotated) const;

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	TArray<FNatureInventoryPickupEntry> GetPlacedItems() const;

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	bool IsCellOccupied(int32 X, int32 Y) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 GridWidth = 6;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup", meta=(ClampMin="1"))
	int32 GridHeight = 4;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory|InventoryPickup")
	TArray<FNatureInventoryPickupEntry> PlacedItems;

private:
	const UInventoryFragment_InventoryPickupItem* GetInventoryPickupItemFragment(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const;
	FNatureInventoryPickupSize GetFootprintForItemDef(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bRotated) const;
	bool CanItemRotate(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const;
	bool IsPlacementValid(const FNatureInventoryPickupPosition& Position, const FNatureInventoryPickupSize& Size) const;
	bool DoesPlacementOverlap(const FNatureInventoryPickupPosition& Position, const FNatureInventoryPickupSize& Size, const UNatureInventoryItemInstance* IgnoredItem = nullptr) const;
	bool TryResolvePlacementForItem(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bAllowRotation, FNatureInventoryPickupPosition& OutPosition, bool& OutRotated) const;
	FNatureInventoryPickupEntry* FindPlacedEntry(UNatureInventoryItemInstance* ItemInstance);
	const FNatureInventoryPickupEntry* FindPlacedEntry(const UNatureInventoryItemInstance* ItemInstance) const;
	bool AddPlacedEntry(UNatureInventoryItemInstance* ItemInstance, TSubclassOf<UNatureInventoryItemDefinition> ItemDef, const FNatureInventoryPickupPosition& Position, bool bRotated);
};
