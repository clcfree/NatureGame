// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_AutoInteract_Focus.h"

#include "Engine/World.h"
#include "Nature/Interaction/InteractionQuery.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_AutoInteract_Focus)

UNatureGameplayAbility_AutoInteract_Focus::UNatureGameplayAbility_AutoInteract_Focus(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureGameplayAbility_AutoInteract_Focus::PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery)
{
	TArray<FInteractionOption> FocusOptions;
	GatherFocusInteractionOptions(InteractionQuery, InteractionScanRange, FocusOptions);

	RefreshTriggeredLatch(FocusOptions);
	UpdateDisplayedOptions(FocusOptions);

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

void UNatureGameplayAbility_AutoInteract_Focus::OnAutoInteractionEnded()
{
	ResetFocusTracking();
}

void UNatureGameplayAbility_AutoInteract_Focus::ResetFocusTracking()
{
	FocusedInteractionIdentity.Reset();
	FocusStartTime = 0.0;
}
