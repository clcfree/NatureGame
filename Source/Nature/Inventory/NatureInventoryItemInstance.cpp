// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryItemInstance.h"
#include "NatureInventoryItemDefinition.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryItemInstance)

UNatureInventoryItemInstance::UNatureInventoryItemInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureInventoryItemInstance::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.AddStack(Tag, StackCount);
}

void UNatureInventoryItemInstance::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.RemoveStack(Tag, StackCount);
}

int32 UNatureInventoryItemInstance::GetStatTagStackCount(FGameplayTag Tag) const
{
	return StatTags.GetStackCount(Tag);
}

bool UNatureInventoryItemInstance::HasStatTag(FGameplayTag Tag) const
{
	return StatTags.ContainsTag(Tag);
}

void UNatureInventoryItemInstance::SetItemDef(TSubclassOf<UNatureInventoryItemDefinition> InDef)
{
	ItemDef = InDef;
}

const UNatureInventoryItemFragment* UNatureInventoryItemInstance::FindFragmentByClass(TSubclassOf<UNatureInventoryItemFragment> FragmentClass) const
{
	if ((ItemDef != nullptr) && (FragmentClass != nullptr))
	{
		return GetDefault<UNatureInventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}

	return nullptr;
}


