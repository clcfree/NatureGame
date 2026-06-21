// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureActivatableWidget.h"
#include "Containers/Ticker.h"
#include "GameplayTagContainer.h"

#include "NatureHUDLayout.generated.h"

class UCommonActivatableWidget;
class UObject;

/**
 * UNatureHUDLayout
 *
 *	Widget used to lay out the player's HUD (typically specified by an Add Widgets action in the experience)
 */
UCLASS(Abstract, BlueprintType, Blueprintable, Meta = (DisplayName = "Nature HUD Layout", Category = "Nature|HUD"))
class UNatureHUDLayout : public UNatureActivatableWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

	UFUNCTION()
	void HandleEscapeAction();

public:
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UCommonActivatableWidget> EscapeMenuClass;
};
