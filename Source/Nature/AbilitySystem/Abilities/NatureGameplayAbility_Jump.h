// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureGameplayAbility.h"
#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "NatureGameplayAbility_Jump.generated.h"

class UObject;
struct FFrame;
struct FGameplayAbilityActorInfo;
struct FGameplayTagContainer;


/**
 * UNatureGameplayAbility_Jump
 *
 *	Gameplay ability used for character jumping.
 */
UCLASS(Abstract)


class NATURE_API  UNatureGameplayAbility_Jump : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:

	UNatureGameplayAbility_Jump(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UFUNCTION(BlueprintCallable, Category = "Nature|Ability")
	void CharacterJumpStart();

	UFUNCTION(BlueprintCallable, Category = "Nature|Ability")
	void CharacterJumpStop();
};
