// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NatureGameplayAbility_AutoInteractBase.h"

#include "NatureGameplayAbility_AutoInteract_Standing.generated.h"

UCLASS()
class UNatureGameplayAbility_AutoInteract_Standing : public UNatureGameplayAbility_AutoInteractBase
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_AutoInteract_Standing(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery) override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float StandingTraceDistance = 150.0f;
};
