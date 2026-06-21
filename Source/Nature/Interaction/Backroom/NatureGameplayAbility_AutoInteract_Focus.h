// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NatureGameplayAbility_AutoInteractBase.h"

#include "NatureGameplayAbility_AutoInteract_Focus.generated.h"

UCLASS()
class UNatureGameplayAbility_AutoInteract_Focus : public UNatureGameplayAbility_AutoInteractBase
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_AutoInteract_Focus(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	virtual void PerformAutoInteractionScan(const FInteractionQuery& InteractionQuery) override;
	virtual void OnAutoInteractionEnded() override;

	void ResetFocusTracking();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Auto Interaction", meta = (ClampMin = "0.0"))
	float FocusTriggerDuration = 2.0f;

private:
	TWeakObjectPtr<UObject> FocusedInteractionIdentity;
	double FocusStartTime = 0.0;
};
