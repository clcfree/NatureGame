// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureSettingScreen.h"

#include "Input/CommonUIInputTypes.h"
#include "Nature/Player/NatureLocalPlayer.h"
#include "Nature/Settings/NatureGameSettingRegistry.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureSettingScreen)

class UGameSettingRegistry;

void UNatureSettingScreen::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	BackHandle = RegisterUIActionBinding(FBindUIActionArgs(BackInputActionData, true, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleBackAction)));
	ApplyHandle = RegisterUIActionBinding(FBindUIActionArgs(ApplyInputActionData, true, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleApplyAction)));
	CancelChangesHandle = RegisterUIActionBinding(FBindUIActionArgs(CancelChangesInputActionData, true, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleCancelChangesAction)));
}

UGameSettingRegistry* UNatureSettingScreen::CreateRegistry()
{
	UNatureGameSettingRegistry* NewRegistry = NewObject<UNatureGameSettingRegistry>();

	if (UNatureLocalPlayer* LocalPlayer = CastChecked<UNatureLocalPlayer>(GetOwningLocalPlayer()))
	{
		NewRegistry->Initialize(LocalPlayer);
	}

	return NewRegistry;
}

void UNatureSettingScreen::HandleBackAction()
{
	if (AttemptToPopNavigation())
	{
		return;
	}

	ApplyChanges();

	DeactivateWidget();
}

void UNatureSettingScreen::HandleApplyAction()
{
	ApplyChanges();
}

void UNatureSettingScreen::HandleCancelChangesAction()
{
	CancelChanges();
}

void UNatureSettingScreen::OnSettingsDirtyStateChanged_Implementation(bool bSettingsDirty)
{
	if (bSettingsDirty)
	{
		if (!GetActionBindings().Contains(ApplyHandle))
		{
			AddActionBinding(ApplyHandle);
		}
		if (!GetActionBindings().Contains(CancelChangesHandle))
		{
			AddActionBinding(CancelChangesHandle);
		}
	}
	else
	{
		RemoveActionBinding(ApplyHandle);
		RemoveActionBinding(CancelChangesHandle);
	}
}
