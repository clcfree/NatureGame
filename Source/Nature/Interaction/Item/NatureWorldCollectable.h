// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"
#include "Nature/Interaction/IInteractableTarget.h"

#include "NatureWorldCollectable.generated.h"

class UObject;
struct FInteractionQuery;

/**
 * 
 */
UCLASS(Abstract, Blueprintable)
class ANatureWorldCollectable : public AActor, public IInteractableTarget
{
	GENERATED_BODY()

public:

	ANatureWorldCollectable();

	virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder) override;

protected:
	UPROPERTY(EditAnywhere)
	FInteractionOption Option;
};
