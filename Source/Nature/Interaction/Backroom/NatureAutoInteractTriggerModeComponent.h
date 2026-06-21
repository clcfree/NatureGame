// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "NatureAutoInteractTypes.h"

#include "NatureAutoInteractTriggerModeComponent.generated.h"

UCLASS(ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class UNatureAutoInteractTriggerModeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNatureAutoInteractTriggerModeComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintPure, Category = "Auto Interaction")
	bool AllowsTriggerMode(ENatureAutoInteractTriggerMode TriggerMode) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Auto Interaction", meta = (Bitmask, BitmaskEnum = "/Script/Nature.ENatureAutoInteractTriggerMode"))
	int32 AllowedTriggerModes = static_cast<int32>(ENatureAutoInteractTriggerMode::Any);
};
