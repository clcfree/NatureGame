// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameSettingRegistry.h"

#include "GameSettingCollection.h"
#include "NatureSettingsShared.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameSettingRegistry)

DEFINE_LOG_CATEGORY(LogNatureGameSettingRegistry);

#define LOCTEXT_NAMESPACE "Nature"

//--------------------------------------
// UNatureGameSettingRegistry
//--------------------------------------

UNatureGameSettingRegistry::UNatureGameSettingRegistry()
{
}

UNatureGameSettingRegistry* UNatureGameSettingRegistry::Get(UNatureLocalPlayer* InLocalPlayer)
{
	UNatureGameSettingRegistry* Registry = FindObject<UNatureGameSettingRegistry>(InLocalPlayer, TEXT("NatureGameSettingRegistry"), EFindObjectFlags::ExactClass);
	if (Registry == nullptr)
	{
		Registry = NewObject<UNatureGameSettingRegistry>(InLocalPlayer, TEXT("NatureGameSettingRegistry"));
		Registry->Initialize(InLocalPlayer);
	}

	return Registry;
}

bool UNatureGameSettingRegistry::IsFinishedInitializing() const
{
	if (Super::IsFinishedInitializing())
	{
		if (UNatureLocalPlayer* LocalPlayer = Cast<UNatureLocalPlayer>(OwningLocalPlayer))
		{
			if (LocalPlayer->GetSharedSettings() == nullptr)
			{
				return false;
			}
		}

		return true;
	}

	return false;
}

void UNatureGameSettingRegistry::OnInitialize(ULocalPlayer* InLocalPlayer)
{
	UNatureLocalPlayer* NatureLocalPlayer = Cast<UNatureLocalPlayer>(InLocalPlayer);

	// VideoSettings = InitializeVideoSettings(NatureLocalPlayer);
	// InitializeVideoSettings_FrameRates(VideoSettings, NatureLocalPlayer);
	// RegisterSetting(VideoSettings);
	//
	// AudioSettings = InitializeAudioSettings(NatureLocalPlayer);
	// RegisterSetting(AudioSettings);

	GameplaySettings = InitializeGameplaySettings(NatureLocalPlayer);
	RegisterSetting(GameplaySettings);
	//
	// MouseAndKeyboardSettings = InitializeMouseAndKeyboardSettings(NatureLocalPlayer);
	// RegisterSetting(MouseAndKeyboardSettings);
	//
	// GamepadSettings = InitializeGamepadSettings(NatureLocalPlayer);
	// RegisterSetting(GamepadSettings);
}

void UNatureGameSettingRegistry::SaveChanges()
{
	Super::SaveChanges();
	
	if (UNatureLocalPlayer* LocalPlayer = Cast<UNatureLocalPlayer>(OwningLocalPlayer))
	{
		// Game user settings need to be applied to handle things like resolution, this saves indirectly
		// LocalPlayer->GetLocalSettings()->ApplySettings(false);
		
		LocalPlayer->GetSharedSettings()->ApplySettings();
		LocalPlayer->GetSharedSettings()->SaveSettings();
	}
}

#undef LOCTEXT_NAMESPACE

