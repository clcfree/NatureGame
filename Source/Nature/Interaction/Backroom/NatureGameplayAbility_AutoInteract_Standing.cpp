// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_AutoInteract_Standing.h"

#include "Nature/Interaction/InteractionQuery.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_AutoInteract_Standing)

UNatureGameplayAbility_AutoInteract_Standing::UNatureGameplayAbility_AutoInteract_Standing(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureGameplayAbility_AutoInteract_Standing::PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery)
{
	TArray<FInteractionOption> StandingOptions;
	GatherStandingInteractionOptions(InteractionQuery, StandingTraceDistance, StandingOptions);

	RefreshTriggeredLatch(StandingOptions);
	UpdateDisplayedOptions(StandingOptions);
	TryTriggerFirstOption(StandingOptions);
}
