// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "AbilitySystemComponent.h"
#include "NatureAttributeSet.h"

#include "NatureCombatSet.generated.h"

class UObject;
struct FFrame;


/**
 * UNatureCombatSet
 *
 *  Class that defines attributes that are necessary for applying damage or healing.
 *	Attribute examples include: damage, healing, attack power, and shield penetrations.
 */
UCLASS(BlueprintType)
class UNatureCombatSet : public UNatureAttributeSet
{
	GENERATED_BODY()

public:

	UNatureCombatSet();

	ATTRIBUTE_ACCESSORS(UNatureCombatSet, BaseDamage);
	ATTRIBUTE_ACCESSORS(UNatureCombatSet, BaseHeal);

private:

	// The base amount of damage to apply in the damage execution.
	UPROPERTY(BlueprintReadOnly, Category = "Nature|Combat", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData BaseDamage;

	// The base amount of healing to apply in the heal execution.
	UPROPERTY(BlueprintReadOnly, Category = "Nature|Combat", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData BaseHeal;
};
