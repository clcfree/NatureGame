// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryItemDefinition.h"

#include "Templates/SubclassOf.h"
#include "UObject/ObjectPtr.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryItemDefinition)

//////////////////////////////////////////////////////////////////////
// UNatureInventoryItemDefinition

UNatureInventoryItemDefinition::UNatureInventoryItemDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

const UNatureInventoryItemFragment* UNatureInventoryItemDefinition::FindFragmentByClass(TSubclassOf<UNatureInventoryItemFragment> FragmentClass) const
{
	if (FragmentClass != nullptr)
	{
		for (UNatureInventoryItemFragment* Fragment : Fragments)
		{
			if (Fragment && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}

	return nullptr;
}

//////////////////////////////////////////////////////////////////////
// UNatureInventoryItemDefinition

const UNatureInventoryItemFragment* UNatureInventoryFunctionLibrary::FindItemDefinitionFragment(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, TSubclassOf<UNatureInventoryItemFragment> FragmentClass)
{
	if ((ItemDef != nullptr) && (FragmentClass != nullptr))
	{
		return GetDefault<UNatureInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}
	return nullptr;
}

