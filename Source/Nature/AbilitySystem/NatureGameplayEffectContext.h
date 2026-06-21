// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameplayEffectTypes.h"

#include "NatureGameplayEffectContext.generated.h"

class AActor;
class INatureAbilitySourceInterface;
class UObject;
class UPhysicalMaterial;

USTRUCT()
struct FNatureGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

	FNatureGameplayEffectContext()
		: FGameplayEffectContext()
	{
	}

	FNatureGameplayEffectContext(AActor* InInstigator, AActor* InEffectCauser)
		: FGameplayEffectContext(InInstigator, InEffectCauser)
	{
	}

	/** Returns the wrapped FNatureGameplayEffectContext from the handle, or nullptr if it doesn't exist or is the wrong type */
	static NATURE_API FNatureGameplayEffectContext* ExtractEffectContext(struct FGameplayEffectContextHandle Handle);

	/** Sets the object used as the ability source */
	void SetAbilitySource(const INatureAbilitySourceInterface* InObject, float InSourceLevel);

	/** Returns the ability source interface associated with the source object. */
	const INatureAbilitySourceInterface* GetAbilitySource() const;

	virtual FGameplayEffectContext* Duplicate() const override
	{
		FNatureGameplayEffectContext* NewContext = new FNatureGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			// Does a deep copy of the hit result
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

	virtual UScriptStruct* GetScriptStruct() const override
	{
		return FNatureGameplayEffectContext::StaticStruct();
	}

	/** Returns the physical material from the hit result if there is one */
	const UPhysicalMaterial* GetPhysicalMaterial() const;

public:
	/** ID to allow the identification of multiple bullets that were part of the same cartridge */
	UPROPERTY()
	int32 CartridgeID = -1;

protected:
	/** Ability Source object (should implement INatureAbilitySourceInterface). */
	UPROPERTY()
	TWeakObjectPtr<const UObject> AbilitySourceObject;
};

template<>
struct TStructOpsTypeTraits<FNatureGameplayEffectContext> : public TStructOpsTypeTraitsBase2<FNatureGameplayEffectContext>
{
	enum
	{
		WithCopy = true
	};
};

