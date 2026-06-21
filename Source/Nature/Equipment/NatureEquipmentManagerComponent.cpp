// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureEquipmentManagerComponent.h"

#include "AbilitySystemGlobals.h"
#include "NatureEquipmentDefinition.h"
#include "NatureEquipmentInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureEquipmentManagerComponent)

//////////////////////////////////////////////////////////////////////
// FNatureAppliedEquipmentEntry

FString FNatureAppliedEquipmentEntry::GetDebugString() const
{
	return FString::Printf(TEXT("%s of %s"), *GetNameSafe(Instance), *GetNameSafe(EquipmentDefinition.Get()));
}

//////////////////////////////////////////////////////////////////////
// FNatureEquipmentList

UNatureAbilitySystemComponent* FNatureEquipmentList::GetAbilitySystemComponent() const
{
	check(OwnerComponent);
	AActor* OwningActor = OwnerComponent->GetOwner();
	return Cast<UNatureAbilitySystemComponent>(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(OwningActor));
}

UNatureEquipmentInstance* FNatureEquipmentList::AddEntry(TSubclassOf<UNatureEquipmentDefinition> EquipmentDefinition)
{
	UNatureEquipmentInstance* Result = nullptr;

	check(EquipmentDefinition != nullptr);
 	check(OwnerComponent);
	
	const UNatureEquipmentDefinition* EquipmentCDO = GetDefault<UNatureEquipmentDefinition>(EquipmentDefinition);

	TSubclassOf<UNatureEquipmentInstance> InstanceType = EquipmentCDO->InstanceType;
	if (InstanceType == nullptr)
	{
		InstanceType = UNatureEquipmentInstance::StaticClass();
	}
	
	FNatureAppliedEquipmentEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.EquipmentDefinition = EquipmentDefinition;
	NewEntry.Instance = NewObject<UNatureEquipmentInstance>(OwnerComponent->GetOwner(), InstanceType);  //@TODO: Using the actor instead of component as the outer due to UE-127172
	Result = NewEntry.Instance;

	if (UNatureAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		for (const TObjectPtr<const UNatureAbilitySet>& AbilitySet : EquipmentCDO->AbilitySetsToGrant)
		{
			AbilitySet->GiveToAbilitySystem(ASC, /*inout*/ &NewEntry.GrantedHandles, Result);
		}
	}
	else
	{
		//@TODO: Warning logging?
	}

	Result->SpawnEquipmentActors(EquipmentCDO->ActorsToSpawn);
	return Result;
}

void FNatureEquipmentList::RemoveEntry(UNatureEquipmentInstance* Instance)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FNatureAppliedEquipmentEntry& Entry = *EntryIt;
		if (Entry.Instance == Instance)
		{
			if (UNatureAbilitySystemComponent* ASC = GetAbilitySystemComponent())
			{
				Entry.GrantedHandles.TakeFromAbilitySystem(ASC);
			}
			Instance->DestroyEquipmentActors();
			EntryIt.RemoveCurrent();
		}
	}
}

//////////////////////////////////////////////////////////////////////
// UNatureEquipmentManagerComponent

UNatureEquipmentManagerComponent::UNatureEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, EquipmentList(this)
{
	bWantsInitializeComponent = true;
}

UNatureEquipmentInstance* UNatureEquipmentManagerComponent::EquipItem(TSubclassOf<UNatureEquipmentDefinition> EquipmentClass)
{
	UNatureEquipmentInstance* Result = nullptr;
	if (EquipmentClass != nullptr)
	{
		Result = EquipmentList.AddEntry(EquipmentClass);
		if (Result != nullptr)
		{
			Result->OnEquipped();
		}
	}
	return Result;
}

void UNatureEquipmentManagerComponent::UnequipItem(UNatureEquipmentInstance* ItemInstance)
{
	if (ItemInstance != nullptr)
	{
		ItemInstance->OnUnequipped();
		EquipmentList.RemoveEntry(ItemInstance);
	}
}


void UNatureEquipmentManagerComponent::InitializeComponent()
{
	Super::InitializeComponent();
}

void UNatureEquipmentManagerComponent::UninitializeComponent()
{
	TArray<UNatureEquipmentInstance*> AllEquipmentInstances;

	// gathering all instances before removal to avoid side effects affecting the equipment list iterator	
	for (const FNatureAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		AllEquipmentInstances.Add(Entry.Instance);
	}

	for (UNatureEquipmentInstance* EquipInstance : AllEquipmentInstances)
	{
		UnequipItem(EquipInstance);
	}

	Super::UninitializeComponent();
}

UNatureEquipmentInstance* UNatureEquipmentManagerComponent::GetFirstInstanceOfType(TSubclassOf<UNatureEquipmentInstance> InstanceType)
{
	for (FNatureAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		if (UNatureEquipmentInstance* Instance = Entry.Instance)
		{
			if (Instance->IsA(InstanceType))
			{
				return Instance;
			}
		}
	}

	return nullptr;
}

TArray<UNatureEquipmentInstance*> UNatureEquipmentManagerComponent::GetEquipmentInstancesOfType(TSubclassOf<UNatureEquipmentInstance> InstanceType) const
{
	TArray<UNatureEquipmentInstance*> Results;
	for (const FNatureAppliedEquipmentEntry& Entry : EquipmentList.Entries)
	{
		if (UNatureEquipmentInstance* Instance = Entry.Instance)
		{
			if (Instance->IsA(InstanceType))
			{
				Results.Add(Instance);
			}
		}
	}
	return Results;
}
