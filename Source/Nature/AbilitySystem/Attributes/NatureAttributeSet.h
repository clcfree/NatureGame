// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "AttributeSet.h"
#include "Nature/AbilitySystem/NatureAbilitySystemComponent.h"

#include "NatureAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_MULTICAST_DELEGATE_SixParams(FNatureAttributeEvent, AActor* /*EffectInstigator*/, AActor* /*EffectCauser*/, const FGameplayEffectSpec* /*EffectSpec*/, float /*EffectMagnitude*/, float /*OldValue*/, float /*NewValue*/);
/**
 * UNatureAttributeSet
 *
 *	Base attribute set class for the project.
 */
UCLASS(MinimalAPI)
class UNatureAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:

	 UNatureAttributeSet();

	 UWorld* GetWorld() const override;

	 UNatureAbilitySystemComponent* GetNatureAbilitySystemComponent() const;
};

