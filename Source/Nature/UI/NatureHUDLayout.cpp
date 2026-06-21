// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureHUDLayout.h"

#include "CommonUIExtensions.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"
#include "Input/CommonUIInputTypes.h"
#include "NativeGameplayTags.h"

#if WITH_EDITOR
#include "CommonUIVisibilitySubsystem.h"
#endif	// WITH_EDITOR

#include "Nature/NatureLogChannels.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureHUDLayout)

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_NatureHUDLayout_UI_LAYER_MENU, "UI.Layer.Menu");
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_NatureHUDLayout_UI_ACTION_ESCAPE, "UI.Action.Escape");


void UNatureHUDLayout::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	RegisterUIActionBinding(FBindUIActionArgs(FUIActionTag::ConvertChecked(TAG_NatureHUDLayout_UI_ACTION_ESCAPE), false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleEscapeAction)));

}

void UNatureHUDLayout::NativeDestruct()
{
	Super::NativeDestruct();
	
}

void UNatureHUDLayout::HandleEscapeAction()
{
	if (ensure(!EscapeMenuClass.IsNull()))
	{
		UCommonUIExtensions::PushStreamedContentToLayer_ForPlayer(GetOwningLocalPlayer(), TAG_NatureHUDLayout_UI_LAYER_MENU, EscapeMenuClass);
	}
}
