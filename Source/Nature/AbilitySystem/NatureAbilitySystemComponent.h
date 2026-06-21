#pragma once
#include "AbilitySystemComponent.h"
#include "NativeGameplayTags.h"
#include "NatureAbilityTagRelationshipMapping.h"
#include "NatureAbilitySystemComponent.generated.h"

NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_AbilityInputBlocked);
UCLASS(MinimalAPI)
class UNatureAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	NATURE_API UNatureAbilitySystemComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	NATURE_API virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;
	
	NATURE_API void ClearAbilityInput();
	
	NATURE_API void AbilityInputTagPressed(const FGameplayTag& InputTag);
	NATURE_API void AbilityInputTagReleased(const FGameplayTag& InputTag);
	
	NATURE_API void ProcessAbilityInput(float DeltaTime, bool bGamePaused);
	
	/** Sets the current tag relationship mapping, if null it will clear it out */
	NATURE_API void SetTagRelationshipMapping(UNatureAbilityTagRelationshipMapping* NewMapping);
	
	/** Looks at ability tags and gathers additional required and blocking tags */
	NATURE_API void GetAdditionalActivationTagRequirements(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer& OutActivationRequired, FGameplayTagContainer& OutActivationBlocked) const;
	
	// Uses a gameplay effect to add the specified dynamic granted tag.
    NATURE_API void AddDynamicTagGameplayEffect(const FGameplayTag& Tag);
   
    // Removes all active instances of the gameplay effect that was used to add the specified dynamic granted tag.
    NATURE_API void RemoveDynamicTagGameplayEffect(const FGameplayTag& Tag);
protected:
	NATURE_API virtual void AbilitySpecInputPressed(FGameplayAbilitySpec& Spec) override;
	NATURE_API virtual void AbilitySpecInputReleased(FGameplayAbilitySpec& Spec) override;
	
	NATURE_API virtual void ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags, bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags) override;
	NATURE_API virtual void HandleChangeAbilityCanBeCanceled(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bCanBeCanceled) override;
	
	NATURE_API void TryActivateAbilitiesOnSpawn();
	
protected:
	// If set, this table is used to look up tag relationships for activate and cancel
	UPROPERTY()
	TObjectPtr<UNatureAbilityTagRelationshipMapping> TagRelationshipMapping;
	
	// Handles to abilities that had their input pressed this frame.
	TArray<FGameplayAbilitySpecHandle> InputPressedSpecHandles;

	// Handles to abilities that had their input released this frame.
	TArray<FGameplayAbilitySpecHandle> InputReleasedSpecHandles;

	// Handles to abilities that have their input held.
	TArray<FGameplayAbilitySpecHandle> InputHeldSpecHandles;
};