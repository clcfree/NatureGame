// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureGameplayAbility.h"
#include "CoreMinimal.h"
#include "NatureGameplayAbility_MultiJump.generated.h"

class UObject;
struct FFrame;
struct FGameplayAbilityActorInfo;
struct FGameplayTagContainer;


/**
 * UNatureGameplayAbility_MultiJump
 *
 *	Gameplay ability used for character jumping.
 */
UCLASS(Abstract)


class NATURE_API  UNatureGameplayAbility_MultiJump : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:

	UNatureGameplayAbility_MultiJump(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UFUNCTION(BlueprintCallable, Category = "Nature|Ability")
	void CharacterJumpStart();

	UFUNCTION(BlueprintCallable, Category = "Nature|Ability")
	void CharacterJumpStop();
	/** Last recorded time when this character started falling */
public:
	float LastFallTime = 0.0f;
};
