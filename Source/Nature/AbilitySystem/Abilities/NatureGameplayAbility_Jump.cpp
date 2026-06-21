// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_Jump.h"

// #include "Nature/Charactor/NatureCharactor.h"


#include "Nature/Charactor/NatureCharactor.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_Jump)

struct FGameplayTagContainer;


UNatureGameplayAbility_Jump::UNatureGameplayAbility_Jump(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UNatureGameplayAbility_Jump::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!ActorInfo || !ActorInfo->AvatarActor.IsValid())
	{
		return false;
	}
	
	const ANatureCharacter* NatureCharacter = Cast<ANatureCharacter>(ActorInfo->AvatarActor.Get());
	if (!NatureCharacter || !NatureCharacter->CanJump())
	{
		return false;
	}
	
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	return true;
}

void UNatureGameplayAbility_Jump::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	// Stop jumping in case the ability blueprint doesn't call it.
	CharacterJumpStop();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UNatureGameplayAbility_Jump::CharacterJumpStart()
{
	if (ANatureCharacter* NatureCharacter = GetNatureCharacterFromActorInfo())
	{
		if (NatureCharacter->IsLocallyControlled() && !NatureCharacter->bPressedJump)
		{
			NatureCharacter->UnCrouch();
			NatureCharacter->Jump();
		}
	}
}

void UNatureGameplayAbility_Jump::CharacterJumpStop()
{
	if (ANatureCharacter* NatureCharacter = GetNatureCharacterFromActorInfo())
	{
		if (NatureCharacter->IsLocallyControlled() && NatureCharacter->bPressedJump)
		{
			NatureCharacter->StopJumping();
		}
	}
}

