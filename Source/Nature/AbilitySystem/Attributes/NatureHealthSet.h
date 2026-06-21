// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureAttributeSet.h"
#include "NativeGameplayTags.h"

#include "NatureHealthSet.generated.h"

class UObject;
struct FFrame;

NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_Damage);
NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageImmunity);
NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_DamageSelfDestruct);
NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_FellOutOfWorld);
NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Nature_Damage_Message);

struct FGameplayEffectModCallbackData;


/**
 * UNatureHealthSet
 *
 *	Class that defines attributes that are necessary for taking damage.
 *	Attribute examples include: health, shields, and resistances.
 */
UCLASS(MinimalAPI, BlueprintType)
class UNatureHealthSet : public UNatureAttributeSet
{
	GENERATED_BODY()

public:

	NATURE_API UNatureHealthSet();

	ATTRIBUTE_ACCESSORS(UNatureHealthSet, Health);
	ATTRIBUTE_ACCESSORS(UNatureHealthSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(UNatureHealthSet, Healing);
	ATTRIBUTE_ACCESSORS(UNatureHealthSet, Damage);

	// Delegate when health changes due to damage/healing, some information may be missing on the client
	mutable FNatureAttributeEvent OnHealthChanged;

	// Delegate when max health changes
	mutable FNatureAttributeEvent OnMaxHealthChanged;

	// Delegate to broadcast when the health attribute reaches zero
	mutable FNatureAttributeEvent OnOutOfHealth;

protected:
	NATURE_API virtual bool PreGameplayEffectExecute(FGameplayEffectModCallbackData& Data) override;
	NATURE_API virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	NATURE_API virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	NATURE_API virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	NATURE_API virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	NATURE_API void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

private:

	// The current health attribute.  The health will be capped by the max health attribute.  Health is hidden from modifiers so only executions can modify it.
	UPROPERTY(BlueprintReadOnly, Category = "Nature|Health", Meta = (HideFromModifiers, AllowPrivateAccess = true))
	FGameplayAttributeData Health;

	// The current max health attribute.  Max health is an attribute since gameplay effects can modify it.
	UPROPERTY(BlueprintReadOnly, Category = "Nature|Health", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData MaxHealth;

	// Used to track when the health reaches 0.
	bool bOutOfHealth;

	// Store the health before any changes 
	float MaxHealthBeforeAttributeChange;
	float HealthBeforeAttributeChange;

	// -------------------------------------------------------------------
	//	Meta Attribute (please keep attributes that aren't 'stateful' below 
	// -------------------------------------------------------------------

	// Incoming healing. This is mapped directly to +Health
	UPROPERTY(BlueprintReadOnly, Category="Nature|Health", Meta=(AllowPrivateAccess=true))
	FGameplayAttributeData Healing;

	// Incoming damage. This is mapped directly to -Health
	UPROPERTY(BlueprintReadOnly, Category="Nature|Health", Meta=(HideFromModifiers, AllowPrivateAccess=true))
	FGameplayAttributeData Damage;
};
