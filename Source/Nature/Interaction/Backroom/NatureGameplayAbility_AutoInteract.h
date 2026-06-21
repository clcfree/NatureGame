// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NatureGameplayAbility_AutoInteractBase.h"

#include "NatureGameplayAbility_AutoInteract.generated.h"

UCLASS()
class UNatureGameplayAbility_AutoInteract : public UNatureGameplayAbility_AutoInteractBase
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_AutoInteract(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery) override;
	virtual void OnAutoInteractionEnded() override;

	void ResetFocusTracking();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction")
	bool bTriggerOnTouch = true;

	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction")
	bool bTriggerOnFocus = true;

	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction")
	bool bTriggerOnStanding = true;

	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float TouchTriggerRadius = 120.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float FocusTriggerDuration = 2.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float StandingTraceDistance = 150.0f;

private:
	TWeakObjectPtr<UObject> FocusedInteractionIdentity;
	double FocusStartTime = 0.0;
};
