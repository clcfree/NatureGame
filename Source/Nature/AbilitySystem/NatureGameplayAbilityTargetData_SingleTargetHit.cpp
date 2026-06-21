// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbilityTargetData_SingleTargetHit.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbilityTargetData_SingleTargetHit)

struct FGameplayEffectContextHandle;

//////////////////////////////////////////////////////////////////////

void FNatureGameplayAbilityTargetData_SingleTargetHit::AddTargetDataToContext(FGameplayEffectContextHandle& Context, bool bIncludeActorArray) const
{
	FGameplayAbilityTargetData_SingleTargetHit::AddTargetDataToContext(Context, bIncludeActorArray);

	// Add game-specific data
	// if (FNatureGameplayEffectContext* TypedContext = FNatureGameplayEffectContext::ExtractEffectContext(Context))
	// {
	// 	TypedContext->CartridgeID = CartridgeID;
	// }
}

bool FNatureGameplayAbilityTargetData_SingleTargetHit::NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess)
{
	FGameplayAbilityTargetData_SingleTargetHit::NetSerialize(Ar, Map, bOutSuccess);

	Ar << CartridgeID;

	return true;
}

