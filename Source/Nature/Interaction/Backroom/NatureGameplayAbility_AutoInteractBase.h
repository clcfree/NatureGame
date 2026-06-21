// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Nature/Interaction/Abilities/NatureGameplayAbility_Interact.h"
#include "NatureAutoInteractTypes.h"
#include "TimerManager.h"
#include "UObject/ObjectKey.h"

#include "NatureGameplayAbility_AutoInteractBase.generated.h"

class AActor;
struct FGameplayAbilityActorInfo;
struct FGameplayAbilityActivationInfo;
struct FGameplayAbilitySpecHandle;
struct FGameplayEventData;
struct FInteractionQuery;
template <typename InterfaceType> class TScriptInterface;
class IInteractableTarget;

UCLASS(Abstract)
class UNatureGameplayAbility_AutoInteractBase : public UNatureGameplayAbility_Interact
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_AutoInteractBase(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

protected:
	virtual void PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery) PURE_VIRTUAL(UNatureGameplayAbility_AutoInteractBase::PerformAutoInteractionScan, );
	virtual void OnAutoInteractionEnded();

	void ScanAutoInteractTargets();

	void BuildInteractionQuery(FInteractionQuery& OutInteractionQuery) const;

	void GatherFocusInteractionOptions(const FInteractionQuery& InteractionQuery, float ScanRange, TArray<FInteractionOption>& OutOptions) const;
	void GatherTouchInteractionOptions(const FInteractionQuery& InteractionQuery, float TriggerRadius, TArray<FInteractionOption>& OutOptions) const;
	void GatherStandingInteractionOptions(const FInteractionQuery& InteractionQuery, float TraceDistance, TArray<FInteractionOption>& OutOptions) const;

	void GatherInteractionOptions(
		const FInteractionQuery& InteractionQuery,
		ENatureAutoInteractTriggerMode TriggerMode,
		const TArray<TScriptInterface<IInteractableTarget>>& InteractableTargets,
		TArray<FInteractionOption>& OutOptions) const;

	void AppendUniqueOptions(TArray<FInteractionOption>& InOutOptions, const TArray<FInteractionOption>& OptionsToAppend) const;
	void SortOptionsByDistance(TArray<FInteractionOption>& InOutOptions) const;
	void RefreshTriggeredLatch(const TArray<FInteractionOption>& DisplayOptions);
	void UpdateDisplayedOptions(const TArray<FInteractionOption>& DisplayOptions);

	bool TryTriggerFirstOption(const TArray<FInteractionOption>& CandidateOptions);
	void TriggerInteractionOption(const FInteractionOption& InteractionOption);

	bool IsInteractionLatched(const FInteractionOption& InteractionOption) const;
	void LatchInteraction(const FInteractionOption& InteractionOption);
	void ResetTriggeredLatch();

	UObject* GetInteractionIdentity(const FInteractionOption& InteractionOption) const;
	AActor* GetInteractionActor(const FInteractionOption& InteractionOption) const;

	bool ResolveInteractionOption(FInteractionOption& InteractionOption, ENatureAutoInteractTriggerMode TriggerMode) const;
	bool DoesInteractionOptionAllowTriggerMode(const FInteractionOption& InteractionOption, ENatureAutoInteractTriggerMode TriggerMode) const;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction")
	bool bShowInteractionIndicators = true;

private:
	FTimerHandle AutoInteractScanTimerHandle;

	TSet<FObjectKey> TriggeredInteractionLatch;
};
