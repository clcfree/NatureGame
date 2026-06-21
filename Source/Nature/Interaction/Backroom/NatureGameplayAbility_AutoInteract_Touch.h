// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NatureGameplayAbility_AutoInteractBase.h"

#include "NatureGameplayAbility_AutoInteract_Touch.generated.h"

UCLASS()
class UNatureGameplayAbility_AutoInteract_Touch : public UNatureGameplayAbility_AutoInteractBase
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_AutoInteract_Touch(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float TouchTriggerRadius = 120.0f;
};
