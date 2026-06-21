// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAutoInteractTriggerModeComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAutoInteractTriggerModeComponent)

UNatureAutoInteractTriggerModeComponent::UNatureAutoInteractTriggerModeComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UNatureAutoInteractTriggerModeComponent::AllowsTriggerMode(ENatureAutoInteractTriggerMode TriggerMode) const
{
	const ENatureAutoInteractTriggerMode AllowedModes = static_cast<ENatureAutoInteractTriggerMode>(AllowedTriggerModes);
	return EnumHasAnyFlags(AllowedModes, TriggerMode);
}
