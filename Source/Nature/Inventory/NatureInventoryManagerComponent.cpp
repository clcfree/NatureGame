// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryManagerComponent.h"

#include "Engine/World.h"
#include "NatureInventoryItemDefinition.h"
#include "NatureInventoryItemInstance.h"
#include "NativeGameplayTags.h"
#include "GameFramework/GameplayMessageSubsystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryManagerComponent)

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Nature_Inventory_Message_StackChanged, "Nature.Inventory.Message.StackChanged");

//////////////////////////////////////////////////////////////////////
// FNatureInventoryEntry

FString FNatureInventoryEntry::GetDebugString() const
{
	TSubclassOf<UNatureInventoryItemDefinition> ItemDef;
	if (Instance != nullptr)
	{
		ItemDef = Instance->GetItemDef();
	}

	return FString::Printf(TEXT("%s (%d x %s)"), *GetNameSafe(Instance), StackCount, *GetNameSafe(ItemDef));
}

void FNatureInventoryList::BroadcastChangeMessage(FNatureInventoryEntry& Entry, int32 OldCount, int32 NewCount)
{
	FNatureInventoryChangeMessage Message;
	Message.InventoryOwner = OwnerComponent;
	Message.Instance = Entry.Instance;
	Message.NewCount = NewCount;
	Message.Delta = NewCount - OldCount;

	UGameplayMessageSubsystem& MessageSystem = UGameplayMessageSubsystem::Get(OwnerComponent->GetWorld());
	MessageSystem.BroadcastMessage(TAG_Nature_Inventory_Message_StackChanged, Message);
}

UNatureInventoryItemInstance* FNatureInventoryList::AddEntry(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount)
{
	UNatureInventoryItemInstance* Result = nullptr;

	check(ItemDef != nullptr);
 	check(OwnerComponent);

	FNatureInventoryEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = NewObject<UNatureInventoryItemInstance>(OwnerComponent->GetOwner());  //@TODO: Using the actor instead of component as the outer due to UE-127172
	NewEntry.Instance->SetItemDef(ItemDef);
	for (UNatureInventoryItemFragment* Fragment : GetDefault<UNatureInventoryItemDefinition>(ItemDef)->Fragments)
	{
		if (Fragment != nullptr)
		{
			Fragment->OnInstanceCreated(NewEntry.Instance);
		}
	}
	NewEntry.StackCount = StackCount;
	Result = NewEntry.Instance;
	return Result;
}

void FNatureInventoryList::AddEntry(UNatureInventoryItemInstance* Instance)
{
	check(OwnerComponent);

	if (!IsValid(Instance))
	{
		return;
	}

	for (const FNatureInventoryEntry& Entry : Entries)
	{
		if (Entry.Instance == Instance)
		{
			return;
		}
	}

	FNatureInventoryEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = Instance;
	NewEntry.StackCount = 1;
}

void FNatureInventoryList::RemoveEntry(UNatureInventoryItemInstance* Instance)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FNatureInventoryEntry& Entry = *EntryIt;
		if (Entry.Instance == Instance)
		{
			EntryIt.RemoveCurrent();
		}
	}
}

TArray<UNatureInventoryItemInstance*> FNatureInventoryList::GetAllItems() const
{
	TArray<UNatureInventoryItemInstance*> Results;
	Results.Reserve(Entries.Num());
	for (const FNatureInventoryEntry& Entry : Entries)
	{
		if (Entry.Instance != nullptr) //@TODO: Would prefer to not deal with this here and hide it further?
		{
			Results.Add(Entry.Instance);
		}
	}
	return Results;
}

//////////////////////////////////////////////////////////////////////
// UNatureInventoryManagerComponent

UNatureInventoryManagerComponent::UNatureInventoryManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, InventoryList(this)
{
}

bool UNatureInventoryManagerComponent::CanAddItemDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount)
{
	//@TODO: Add support for stack limit / uniqueness checks / etc...
	return true;
}

UNatureInventoryItemInstance* UNatureInventoryManagerComponent::AddItemDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount)
{
	UNatureInventoryItemInstance* Result = nullptr;
	if (ItemDef != nullptr)
	{
		Result = InventoryList.AddEntry(ItemDef, StackCount);
	}
	return Result;
}

void UNatureInventoryManagerComponent::AddItemInstance(UNatureInventoryItemInstance* ItemInstance)
{
	InventoryList.AddEntry(ItemInstance);
}

void UNatureInventoryManagerComponent::RemoveItemInstance(UNatureInventoryItemInstance* ItemInstance)
{
	InventoryList.RemoveEntry(ItemInstance);
}

TArray<UNatureInventoryItemInstance*> UNatureInventoryManagerComponent::GetAllItems() const
{
	return InventoryList.GetAllItems();
}

bool UNatureInventoryManagerComponent::HasItemInstance(const UNatureInventoryItemInstance* ItemInstance) const
{
	for (const FNatureInventoryEntry& Entry : InventoryList.Entries)
	{
		if (Entry.Instance == ItemInstance)
		{
			return true;
		}
	}

	return false;
}

int32 UNatureInventoryManagerComponent::GetItemStackCount(const UNatureInventoryItemInstance* ItemInstance) const
{
	for (const FNatureInventoryEntry& Entry : InventoryList.Entries)
	{
		if (Entry.Instance == ItemInstance)
		{
			return Entry.StackCount;
		}
	}

	return 0;
}

UNatureInventoryItemInstance* UNatureInventoryManagerComponent::FindFirstItemStackByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const
{
	for (const FNatureInventoryEntry& Entry : InventoryList.Entries)
	{
		UNatureInventoryItemInstance* Instance = Entry.Instance;

		if (IsValid(Instance))
		{
			if (Instance->GetItemDef() == ItemDef)
			{
				return Instance;
			}
		}
	}

	return nullptr;
}

int32 UNatureInventoryManagerComponent::GetTotalItemCountByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const
{
	int32 TotalCount = 0;
	for (const FNatureInventoryEntry& Entry : InventoryList.Entries)
	{
		UNatureInventoryItemInstance* Instance = Entry.Instance;

		if (IsValid(Instance))
		{
			if (Instance->GetItemDef() == ItemDef)
			{
				++TotalCount;
			}
		}
	}

	return TotalCount;
}

bool UNatureInventoryManagerComponent::ConsumeItemsByDefinition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 NumToConsume)
{
	//@TODO: N squared right now as there's no acceleration structure
	int32 TotalConsumed = 0;
	while (TotalConsumed < NumToConsume)
	{
		if (UNatureInventoryItemInstance* Instance = FindFirstItemStackByDefinition(ItemDef))
		{
			InventoryList.RemoveEntry(Instance);
			++TotalConsumed;
		}
		else
		{
			return false;
		}
	}

	return TotalConsumed == NumToConsume;
}

//////////////////////////////////////////////////////////////////////
//

// UCLASS(Abstract)
// class UNatureInventoryFilter : public UObject
// {
// public:
// 	virtual bool PassesFilter(UNatureInventoryItemInstance* Instance) const { return true; }
// };

// UCLASS()
// class UNatureInventoryFilter_HasTag : public UNatureInventoryFilter
// {
// public:
// 	virtual bool PassesFilter(UNatureInventoryItemInstance* Instance) const { return true; }
// };


