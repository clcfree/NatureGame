// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureWorldCollectable.h"

#include "Async/TaskGraphInterfaces.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureWorldCollectable)

struct FInteractionQuery;

ANatureWorldCollectable::ANatureWorldCollectable()
{
}

void ANatureWorldCollectable::GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder)
{
	InteractionBuilder.AddInteractionOption(Option);
}
