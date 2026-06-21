// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayEffectContext.h"

#include "NatureAbilitySourceInterface.h"
#include "Engine/HitResult.h"
#include "PhysicalMaterials/PhysicalMaterial.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayEffectContext)

FNatureGameplayEffectContext* FNatureGameplayEffectContext::ExtractEffectContext(struct FGameplayEffectContextHandle Handle)
{
	FGameplayEffectContext* BaseEffectContext = Handle.Get();
	if ((BaseEffectContext != nullptr) && BaseEffectContext->GetScriptStruct()->IsChildOf(FNatureGameplayEffectContext::StaticStruct()))
	{
		return (FNatureGameplayEffectContext*)BaseEffectContext;
	}

	return nullptr;
}

void FNatureGameplayEffectContext::SetAbilitySource(const INatureAbilitySourceInterface* InObject, float InSourceLevel)
{
	AbilitySourceObject = MakeWeakObjectPtr(Cast<const UObject>(InObject));
	//SourceLevel = InSourceLevel;
}

const INatureAbilitySourceInterface* FNatureGameplayEffectContext::GetAbilitySource() const
{
	return Cast<INatureAbilitySourceInterface>(AbilitySourceObject.Get());
}

const UPhysicalMaterial* FNatureGameplayEffectContext::GetPhysicalMaterial() const
{
	if (const FHitResult* HitResultPtr = GetHitResult())
	{
		return HitResultPtr->PhysMaterial.Get();
	}
	return nullptr;
}

