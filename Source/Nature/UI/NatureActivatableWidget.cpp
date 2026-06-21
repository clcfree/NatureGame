// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureActivatableWidget.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureActivatableWidget)

UNatureActivatableWidget::UNatureActivatableWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

TOptional<FUIInputConfig> UNatureActivatableWidget::GetDesiredInputConfig() const
{
	switch (InputConfig)
	{
	case ENatureWidgetInputMode::GameAndMenu:
		return FUIInputConfig(ECommonInputMode::All, GameMouseCaptureMode);
	case ENatureWidgetInputMode::Game:
		return FUIInputConfig(ECommonInputMode::Game, GameMouseCaptureMode);
	case ENatureWidgetInputMode::Menu:
		return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
	case ENatureWidgetInputMode::Default:
	default:
		return TOptional<FUIInputConfig>();
	}
}
