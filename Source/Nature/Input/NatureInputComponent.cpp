// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInputComponent.h"

#include "EnhancedInputSubsystems.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInputComponent)

class UNatureInputConfig;

UNatureInputComponent::UNatureInputComponent(const FObjectInitializer& ObjectInitializer)
{
}

void UNatureInputComponent::AddInputMappings(const UNatureInputConfig* InputConfig, UEnhancedInputLocalPlayerSubsystem* InputSubsystem) const
{
	check(InputConfig);
	check(InputSubsystem);

	// Here you can handle any custom logic to add something from your input config if required
}

void UNatureInputComponent::RemoveInputMappings(const UNatureInputConfig* InputConfig, UEnhancedInputLocalPlayerSubsystem* InputSubsystem) const
{
	check(InputConfig);
	check(InputSubsystem);

	// Here you can handle any custom logic to remove input mappings that you may have added above
}

void UNatureInputComponent::RemoveBinds(TArray<uint32>& BindHandles)
{
	for (uint32 Handle : BindHandles)
	{
		RemoveBindingByHandle(Handle);
	}
	BindHandles.Reset();
}
