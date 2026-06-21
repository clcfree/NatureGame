// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_MultiJump.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Nature/Charactor/NatureCharacterMovementComponent.h"
#include "Nature/Charactor/NatureCharactor.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_MultiJump)

struct FGameplayTagContainer;


UNatureGameplayAbility_MultiJump::UNatureGameplayAbility_MultiJump(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

bool UNatureGameplayAbility_MultiJump::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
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

	// if (NatureCharacter->GetCharacterMovement()->IsFalling())
	// {
	// }
  	return true;
}

void UNatureGameplayAbility_MultiJump::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UNatureGameplayAbility_MultiJump::CharacterJumpStart()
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

void UNatureGameplayAbility_MultiJump::CharacterJumpStop()
{
	if (ANatureCharacter* NatureCharacter = GetNatureCharacterFromActorInfo())
	{
		if (NatureCharacter->IsLocallyControlled() && NatureCharacter->bPressedJump)
		{
 			NatureCharacter->StopJumping();
		}
	}
}

