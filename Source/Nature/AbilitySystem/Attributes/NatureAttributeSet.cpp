// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAttributeSet.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAttributeSet)

class UWorld;


UNatureAttributeSet::UNatureAttributeSet()
{
}

UWorld* UNatureAttributeSet::GetWorld() const
{
	const UObject* Outer = GetOuter();
	check(Outer);

	return Outer->GetWorld();
}

UNatureAbilitySystemComponent* UNatureAttributeSet::GetNatureAbilitySystemComponent() const
{
	return Cast<UNatureAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}

