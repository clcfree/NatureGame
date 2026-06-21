// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "NatureInventoryManagerComponent.generated.h"

class UNatureInventoryItemDefinition;
class UNatureInventoryItemInstance;
class UNatureInventoryManagerComponent;
class UObject;
struct FFrame;
struct FNatureInventoryList;

/** A message when an item is added to the inventory */
USTRUCT(BlueprintType)
struct FNatureInventoryChangeMessage
{
	GENERATED_BODY()

	//@TODO: Tag based names+owning actors for inventories instead of directly exposing the component?
	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	TObjectPtr<UActorComponent> InventoryOwner = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = Inventory)
	TObjectPtr<UNatureInventoryItemInstance> Instance = nullptr;

	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	int32 NewCount = 0;

	UPROPERTY(BlueprintReadOnly, Category=Inventory)
	int32 Delta = 0;
};

/** A single entry in an inventory */
USTRUCT(BlueprintType)
struct FNatureInventoryEntry
{
	GENERATED_BODY()

	FNatureInventoryEntry()
	{}

	FString GetDebugString() const;

private:
	friend FNatureInventoryList;
	friend UNatureInventoryManagerComponent;

	UPROPERTY()
	TObjectPtr<UNatureInventoryItemInstance> Instance = nullptr;

	UPROPERTY()
	int32 StackCount = 0;

	UPROPERTY()
	int32 LastObservedCount = INDEX_NONE;
};

/** List of inventory items */
USTRUCT(BlueprintType)
struct FNatureInventoryList
{
	GENERATED_BODY()

	FNatureInventoryList()
		: OwnerComponent(nullptr)
	{
	}

	FNatureInventoryList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

	TArray<UNatureInventoryItemInstance*> GetAllItems() const;

public:
	UNatureInventoryItemInstance* AddEntry(TSubclassOf<UNatureInventoryItemDefinition> ItemClass, int32 StackCount);
	void AddEntry(UNatureInventoryItemInstance* Instance);

	void RemoveEntry(UNatureInventoryItemInstance* Instance);

private:
	void BroadcastChangeMessage(FNatureInventoryEntry& Entry, int32 OldCount, int32 NewCount);

private:
	friend UNatureInventoryManagerComponent;

private:
	// Replicated list of items
	UPROPERTY()
	TArray<FNatureInventoryEntry> Entries;

	UPROPERTY()
	TObjectPtr<UActorComponent> OwnerComponent;
};

/**
 * Manages an inventory
 */
UCLASS(MinimalAPI, BlueprintType)
class UNatureInventoryManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	NATURE_API UNatureInventoryManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	NATURE_API bool CanAddItemDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	NATURE_API UNatureInventoryItemInstance* AddItemDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	NATURE_API void AddItemInstance(UNatureInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	NATURE_API void RemoveItemInstance(UNatureInventoryItemInstance* ItemInstance);

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	NATURE_API TArray<UNatureInventoryItemInstance*> GetAllItems() const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	NATURE_API bool HasItemInstance(const UNatureInventoryItemInstance* ItemInstance) const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	NATURE_API int32 GetItemStackCount(const UNatureInventoryItemInstance* ItemInstance) const;

	UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	NATURE_API UNatureInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const;

	NATURE_API int32 GetTotalItemCountByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const;
	NATURE_API bool ConsumeItemsByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 NumToConsume);

private:
	UPROPERTY()
	FNatureInventoryList InventoryList;
};
