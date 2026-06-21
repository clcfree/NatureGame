// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_InventoryPickup.h"

#include "GameFramework/Pawn.h"
#include "Nature/Inventory/InventoryPickup/NatureInventoryPickupComponent.h"
#include "Nature/Player/NaturePlayerController.h"
#include "NatureInventoryPickupItem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_InventoryPickup)

UNatureGameplayAbility_InventoryPickup::UNatureGameplayAbility_InventoryPickup(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UNatureGameplayAbility_InventoryPickup::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	bool bPickupSucceeded = false;

	if (UNatureInventoryPickupComponent* InventoryComponent = ResolveInventoryComponent())
	{
		if (const ANatureInventoryPickupItem* PickupActor = TriggerEventData ? Cast<ANatureInventoryPickupItem>(TriggerEventData->Target.Get()) : nullptr)
		{
			bPickupSucceeded = const_cast<ANatureInventoryPickupItem*>(PickupActor)->TryPickupIntoInventory(InventoryComponent);
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, !bPickupSucceeded);
}

UNatureInventoryPickupComponent* UNatureGameplayAbility_InventoryPickup::ResolveInventoryComponent() const
{
	if (ANaturePlayerController* PlayerController = GetNaturePlayerControllerFromActorInfo())
	{
		if (APawn* ControlledPawn = PlayerController->GetPawn())
		{
			if (UNatureInventoryPickupComponent* InventoryComponent = ControlledPawn->FindComponentByClass<UNatureInventoryPickupComponent>())
			{
				return InventoryComponent;
			}
		}
	}

	if (AActor* AvatarActor = GetAvatarActorFromActorInfo())
	{
		return AvatarActor->FindComponentByClass<UNatureInventoryPickupComponent>();
	}

	return nullptr;
}
