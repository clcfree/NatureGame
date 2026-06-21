// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryPickupComponent.h"

#include "InventoryFragment_InventoryPickupItem.h"
#include "Nature/Inventory/NatureInventoryItemDefinition.h"
#include "Nature/Inventory/NatureInventoryItemInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryPickupComponent)

UNatureInventoryPickupComponent::UNatureInventoryPickupComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

bool UNatureInventoryPickupComponent::ResizeBackpack(int32 NewWidth, int32 NewHeight)
{
	NewWidth = FMath::Max(1, NewWidth);
	NewHeight = FMath::Max(1, NewHeight);

	for (const FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		if ((Entry.Position.X + Entry.Size.Width) > NewWidth || (Entry.Position.Y + Entry.Size.Height) > NewHeight)
		{
			return false;
		}
	}

	GridWidth = NewWidth;
	GridHeight = NewHeight;
	return true;
}

FNatureInventoryPickupSize UNatureInventoryPickupComponent::GetBackpackSize() const
{
	FNatureInventoryPickupSize Result;
	Result.Width = GridWidth;
	Result.Height = GridHeight;
	return Result;
}

UNatureInventoryItemInstance* UNatureInventoryPickupComponent::TryAddItemDefinitionToBackpack(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, int32 StackCount, bool bAllowRotation)
{
	FNatureInventoryPickupPosition Position;
	bool bRotated = false;
	if (!TryResolvePlacementForItem(ItemDef, bAllowRotation, Position, bRotated))
	{
		return nullptr;
	}

	UNatureInventoryItemInstance* ItemInstance = AddItemDefinition(ItemDef, StackCount);
	if (!ItemInstance)
	{
		return nullptr;
	}

	if (!AddPlacedEntry(ItemInstance, ItemDef, Position, bRotated))
	{
		RemoveItemInstance(ItemInstance);
		return nullptr;
	}

	return ItemInstance;
}

bool UNatureInventoryPickupComponent::TryAddItemDefinitionAtPosition(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, FNatureInventoryPickupPosition Position, bool bRotated, int32 StackCount)
{
	if (!CanPlaceItemAt(ItemDef, Position, bRotated))
	{
		return false;
	}

	UNatureInventoryItemInstance* ItemInstance = AddItemDefinition(ItemDef, StackCount);
	if (!ItemInstance)
	{
		return false;
	}

	if (!AddPlacedEntry(ItemInstance, ItemDef, Position, bRotated))
	{
		RemoveItemInstance(ItemInstance);
		return false;
	}

	return true;
}

bool UNatureInventoryPickupComponent::TryAddItemInstanceToBackpack(UNatureInventoryItemInstance* ItemInstance, bool bAllowRotation)
{
	if (!IsValid(ItemInstance) || FindPlacedEntry(ItemInstance) != nullptr)
	{
		return false;
	}

	FNatureInventoryPickupPosition Position;
	bool bRotated = false;
	if (!TryResolvePlacementForItem(ItemInstance->GetItemDef(), bAllowRotation, Position, bRotated))
	{
		return false;
	}

	return TryAddItemInstanceAtPosition(ItemInstance, Position, bRotated);
}

bool UNatureInventoryPickupComponent::TryAddItemInstanceAtPosition(UNatureInventoryItemInstance* ItemInstance, FNatureInventoryPickupPosition Position, bool bRotated)
{
	if (!IsValid(ItemInstance) || FindPlacedEntry(ItemInstance) != nullptr || !CanPlaceItemAt(ItemInstance->GetItemDef(), Position, bRotated))
	{
		return false;
	}

	if (!HasItemInstance(ItemInstance))
	{
		AddItemInstance(ItemInstance);
	}

	return AddPlacedEntry(ItemInstance, ItemInstance->GetItemDef(), Position, bRotated);
}

bool UNatureInventoryPickupComponent::MoveItemInBackpack(UNatureInventoryItemInstance* ItemInstance, FNatureInventoryPickupPosition NewPosition, bool bRotated)
{
	FNatureInventoryPickupEntry* ExistingEntry = FindPlacedEntry(ItemInstance);
	if (!ExistingEntry)
	{
		return false;
	}

	if (bRotated && !CanItemRotate(ItemInstance->GetItemDef()))
	{
		return false;
	}

	const FNatureInventoryPickupSize NewSize = GetFootprintForItemDef(ItemInstance->GetItemDef(), bRotated);
	if (!IsPlacementValid(NewPosition, NewSize) || DoesPlacementOverlap(NewPosition, NewSize, ItemInstance))
	{
		return false;
	}

	ExistingEntry->Position = NewPosition;
	ExistingEntry->Size = NewSize;
	ExistingEntry->bRotated = bRotated;
	return true;
}

bool UNatureInventoryPickupComponent::RotateItemInBackpack(UNatureInventoryItemInstance* ItemInstance)
{
	const FNatureInventoryPickupEntry* ExistingEntry = FindPlacedEntry(ItemInstance);
	if (!ExistingEntry || !CanItemRotate(ItemInstance->GetItemDef()))
	{
		return false;
	}

	return MoveItemInBackpack(ItemInstance, ExistingEntry->Position, !ExistingEntry->bRotated);
}

bool UNatureInventoryPickupComponent::RemoveItemFromBackpack(UNatureInventoryItemInstance* ItemInstance, bool bRemoveFromInventory)
{
	for (int32 Index = 0; Index < PlacedItems.Num(); ++Index)
	{
		if (PlacedItems[Index].Instance == ItemInstance)
		{
			PlacedItems.RemoveAt(Index);
			if (bRemoveFromInventory)
			{
				RemoveItemInstance(ItemInstance);
			}
			return true;
		}
	}

	return false;
}

bool UNatureInventoryPickupComponent::CanPlaceItemAt(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, FNatureInventoryPickupPosition Position, bool bRotated) const
{
	if (bRotated && !CanItemRotate(ItemDef))
	{
		return false;
	}

	const FNatureInventoryPickupSize Size = GetFootprintForItemDef(ItemDef, bRotated);
	return IsPlacementValid(Position, Size) && !DoesPlacementOverlap(Position, Size);
}

bool UNatureInventoryPickupComponent::FindFirstAvailableSlot(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bAllowRotation, FNatureInventoryPickupPosition& OutPosition, bool& OutRotated) const
{
	return TryResolvePlacementForItem(ItemDef, bAllowRotation, OutPosition, OutRotated);
}

TArray<FNatureInventoryPickupEntry> UNatureInventoryPickupComponent::GetPlacedItems() const
{
	return PlacedItems;
}

bool UNatureInventoryPickupComponent::IsCellOccupied(int32 X, int32 Y) const
{
	for (const FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		const bool bInsideX = X >= Entry.Position.X && X < (Entry.Position.X + Entry.Size.Width);
		const bool bInsideY = Y >= Entry.Position.Y && Y < (Entry.Position.Y + Entry.Size.Height);
		if (bInsideX && bInsideY)
		{
			return true;
		}
	}

	return false;
}

const UInventoryFragment_InventoryPickupItem* UNatureInventoryPickupComponent::GetInventoryPickupItemFragment(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const
{
	if (ItemDef == nullptr)
	{
		return nullptr;
	}

	return Cast<const UInventoryFragment_InventoryPickupItem>(GetDefault<UNatureInventoryItemDefinition>(ItemDef)->FindFragmentByClass(UInventoryFragment_InventoryPickupItem::StaticClass()));
}

FNatureInventoryPickupSize UNatureInventoryPickupComponent::GetFootprintForItemDef(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bRotated) const
{
	FNatureInventoryPickupSize Size;

	if (const UInventoryFragment_InventoryPickupItem* Fragment = GetInventoryPickupItemFragment(ItemDef))
	{
		const FIntPoint Footprint = Fragment->GetFootprint(bRotated && Fragment->bCanRotate);
		Size.Width = Footprint.X;
		Size.Height = Footprint.Y;
	}

	return Size;
}

bool UNatureInventoryPickupComponent::CanItemRotate(TSubclassOf<UNatureInventoryItemDefinition> ItemDef) const
{
	if (const UInventoryFragment_InventoryPickupItem* Fragment = GetInventoryPickupItemFragment(ItemDef))
	{
		return Fragment->bCanRotate;
	}

	return false;
}

bool UNatureInventoryPickupComponent::IsPlacementValid(const FNatureInventoryPickupPosition& Position, const FNatureInventoryPickupSize& Size) const
{
	return Position.X >= 0
		&& Position.Y >= 0
		&& Size.Width > 0
		&& Size.Height > 0
		&& (Position.X + Size.Width) <= GridWidth
		&& (Position.Y + Size.Height) <= GridHeight;
}

bool UNatureInventoryPickupComponent::DoesPlacementOverlap(const FNatureInventoryPickupPosition& Position, const FNatureInventoryPickupSize& Size, const UNatureInventoryItemInstance* IgnoredItem) const
{
	const int32 Left = Position.X;
	const int32 Top = Position.Y;
	const int32 Right = Left + Size.Width;
	const int32 Bottom = Top + Size.Height;

	for (const FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		if (Entry.Instance == IgnoredItem)
		{
			continue;
		}

		const int32 EntryLeft = Entry.Position.X;
		const int32 EntryTop = Entry.Position.Y;
		const int32 EntryRight = EntryLeft + Entry.Size.Width;
		const int32 EntryBottom = EntryTop + Entry.Size.Height;

		const bool bOverlaps = Left < EntryRight && Right > EntryLeft && Top < EntryBottom && Bottom > EntryTop;
		if (bOverlaps)
		{
			return true;
		}
	}

	return false;
}

bool UNatureInventoryPickupComponent::TryResolvePlacementForItem(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, bool bAllowRotation, FNatureInventoryPickupPosition& OutPosition, bool& OutRotated) const
{
	if (ItemDef == nullptr)
	{
		return false;
	}

	const bool bTryRotatedPlacement = bAllowRotation && CanItemRotate(ItemDef);
	for (int32 RotationIndex = 0; RotationIndex < (bTryRotatedPlacement ? 2 : 1); ++RotationIndex)
	{
		const bool bRotated = RotationIndex == 1;
		const FNatureInventoryPickupSize Size = GetFootprintForItemDef(ItemDef, bRotated);
		for (int32 Y = 0; Y <= (GridHeight - Size.Height); ++Y)
		{
			for (int32 X = 0; X <= (GridWidth - Size.Width); ++X)
			{
				FNatureInventoryPickupPosition Candidate;
				Candidate.X = X;
				Candidate.Y = Y;

				if (!DoesPlacementOverlap(Candidate, Size))
				{
					OutPosition = Candidate;
					OutRotated = bRotated;
					return true;
				}
			}
		}
	}

	return false;
}

FNatureInventoryPickupEntry* UNatureInventoryPickupComponent::FindPlacedEntry(UNatureInventoryItemInstance* ItemInstance)
{
	for (FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		if (Entry.Instance == ItemInstance)
		{
			return &Entry;
		}
	}

	return nullptr;
}

const FNatureInventoryPickupEntry* UNatureInventoryPickupComponent::FindPlacedEntry(const UNatureInventoryItemInstance* ItemInstance) const
{
	for (const FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		if (Entry.Instance == ItemInstance)
		{
			return &Entry;
		}
	}

	return nullptr;
}

bool UNatureInventoryPickupComponent::AddPlacedEntry(UNatureInventoryItemInstance* ItemInstance, TSubclassOf<UNatureInventoryItemDefinition> ItemDef, const FNatureInventoryPickupPosition& Position, bool bRotated)
{
	if (!IsValid(ItemInstance) || FindPlacedEntry(ItemInstance) != nullptr)
	{
		return false;
	}

	if (bRotated && !CanItemRotate(ItemDef))
	{
		return false;
	}

	const FNatureInventoryPickupSize Size = GetFootprintForItemDef(ItemDef, bRotated);
	if (!IsPlacementValid(Position, Size) || DoesPlacementOverlap(Position, Size, ItemInstance))
	{
		return false;
	}

	FNatureInventoryPickupEntry& NewEntry = PlacedItems.AddDefaulted_GetRef();
	NewEntry.Instance = ItemInstance;
	NewEntry.Position = Position;
	NewEntry.Size = Size;
	NewEntry.bRotated = bRotated;
	return true;
}
