// Copyright Epic Games, Inc. All Rights Reserved.

#include "InventoryFragment_InventoryPickupItem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(InventoryFragment_InventoryPickupItem)

FIntPoint UInventoryFragment_InventoryPickupItem::GetFootprint(bool bRotated) const
{
	const int32 ClampedWidth = FMath::Max(1, Width);
	const int32 ClampedHeight = FMath::Max(1, Height);

	return bRotated ? FIntPoint(ClampedHeight, ClampedWidth) : FIntPoint(ClampedWidth, ClampedHeight);
}
