// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryPickupItem.h"

#include "NatureInventoryPickupComponent.h"
#include "NatureGameplayAbility_InventoryPickup.h"
#include "Nature/Inventory/NatureInventoryItemDefinition.h"
#include "Nature/Physics/LyraCollisionChannels.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryPickupItem)

ANatureInventoryPickupItem::ANatureInventoryPickupItem()
{
	PickupMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMeshComponent"));
	SetRootComponent(PickupMeshComponent);

	PickupMeshComponent->SetMobility(EComponentMobility::Movable);
	PickupMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PickupMeshComponent->SetCollisionObjectType(ECC_WorldDynamic);
	PickupMeshComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	PickupMeshComponent->SetCollisionResponseToChannel(Nature_TraceChannel_Interaction, ECR_Block);
	PickupMeshComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	PickupMeshComponent->SetGenerateOverlapEvents(true);

	PickupTemplate.StackCount = 1;

	Option.Text = FText::FromString(TEXT("Pick Up"));
	Option.SubText = FText::FromString(TEXT("Store in Inventory Pickup backpack"));
	Option.InteractionAbilityToGrant = UNatureGameplayAbility_InventoryPickup::StaticClass();
}

FInventoryPickup ANatureInventoryPickupItem::GetPickupInventory() const
{
	FInventoryPickup PickupInventory;
	if (PickupTemplate.ItemDef != nullptr && PickupTemplate.StackCount > 0)
	{
		PickupInventory.Templates.Add(PickupTemplate);
	}

	return PickupInventory;
}

bool ANatureInventoryPickupItem::TryPickupIntoInventory(UNatureInventoryPickupComponent* InventoryComponent)
{
	if (bPickupConsumed || IsActorBeingDestroyed() || !InventoryComponent || PickupTemplate.ItemDef == nullptr || PickupTemplate.StackCount <= 0)
	{
		return false;
	}

	bPickupConsumed = true;

	if (!InventoryComponent->TryAddItemDefinitionToBackpack(PickupTemplate.ItemDef, PickupTemplate.StackCount))
	{
		bPickupConsumed = false;
		return false;
	}

	SetActorEnableCollision(false);
	SetActorHiddenInGame(true);
	Destroy();
	return true;
}
