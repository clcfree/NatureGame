// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_AutoInteract.h"

#include "Engine/World.h"
#include "Nature/Interaction/InteractionQuery.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_AutoInteract)

UNatureGameplayAbility_AutoInteract::UNatureGameplayAbility_AutoInteract(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureGameplayAbility_AutoInteract::PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery)
{
	TArray<FInteractionOption> FocusOptions;
	TArray<FInteractionOption> TouchOptions;
	TArray<FInteractionOption> StandingOptions;
	TArray<FInteractionOption> DisplayOptions;

	if (bTriggerOnFocus)
	{
		GatherFocusInteractionOptions(InteractionQuery, InteractionScanRange, FocusOptions);
		AppendUniqueOptions(DisplayOptions, FocusOptions);
	}
	else
	{
		ResetFocusTracking();
	}

	if (bTriggerOnTouch)
	{
		GatherTouchInteractionOptions(InteractionQuery, TouchTriggerRadius, TouchOptions);
		AppendUniqueOptions(DisplayOptions, TouchOptions);
	}

	if (bTriggerOnStanding)
	{
		GatherStandingInteractionOptions(InteractionQuery, StandingTraceDistance, StandingOptions);
		AppendUniqueOptions(DisplayOptions, StandingOptions);
	}

	SortOptionsByDistance(DisplayOptions);
	RefreshTriggeredLatch(DisplayOptions);
	UpdateDisplayedOptions(DisplayOptions);

	if (bTriggerOnStanding && TryTriggerFirstOption(StandingOptions))
	{
		return;
	}

	if (bTriggerOnTouch && TryTriggerFirstOption(TouchOptions))
	{
		return;
	}

	if (!bTriggerOnFocus)
	{
		return;
	}

	if (FocusOptions.IsEmpty())
	{
		ResetFocusTracking();
		return;
	}

	const FInteractionOption& FocusOption = FocusOptions[0];
	UObject* FocusIdentity = GetInteractionIdentity(FocusOption);
	if (!FocusIdentity)
	{
		ResetFocusTracking();
		return;
	}

	if (FocusedInteractionIdentity.Get() != FocusIdentity)
	{
		FocusedInteractionIdentity = FocusIdentity;
		FocusStartTime = GetWorld()->GetTimeSeconds();
		return;
	}

	if ((GetWorld()->GetTimeSeconds() - FocusStartTime) < FocusTriggerDuration)
	{
		return;
	}

	if (IsInteractionLatched(FocusOption))
	{
		return;
	}

	LatchInteraction(FocusOption);
	TriggerInteractionOption(FocusOption);
}

void UNatureGameplayAbility_AutoInteract::OnAutoInteractionEnded()
{
	ResetFocusTracking();
}

void UNatureGameplayAbility_AutoInteract::ResetFocusTracking()
{
	FocusedInteractionIdentity.Reset();
	FocusStartTime = 0.0;
}
