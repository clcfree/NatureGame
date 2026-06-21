// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAbilitySystemGlobals.h"

#include "NatureGameplayEffectContext.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAbilitySystemGlobals)

struct FGameplayEffectContext;

UNatureAbilitySystemGlobals::UNatureAbilitySystemGlobals(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

FGameplayEffectContext* UNatureAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FNatureGameplayEffectContext();
}

