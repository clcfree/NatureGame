// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_AutoInteract_Touch.h"

#include "Nature/Interaction/InteractionQuery.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_AutoInteract_Touch)

UNatureGameplayAbility_AutoInteract_Touch::UNatureGameplayAbility_AutoInteract_Touch(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureGameplayAbility_AutoInteract_Touch::PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery)
{
	TArray<FInteractionOption> TouchOptions;
	GatherTouchInteractionOptions(InteractionQuery, TouchTriggerRadius, TouchOptions);

	RefreshTriggeredLatch(TouchOptions);
	UpdateDisplayedOptions(TouchOptions);
	TryTriggerFirstOption(TouchOptions);
}
