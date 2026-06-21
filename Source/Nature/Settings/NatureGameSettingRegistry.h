// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "DataSource/GameSettingDataSourceDynamic.h" // IWYU pragma: keep
#include "GameSettingRegistry.h"
#include "Nature/Player/NatureLocalPlayer.h"

#include "NatureGameSettingRegistry.generated.h"

class ULocalPlayer;
class UObject;

//--------------------------------------
// UNatureGameSettingRegistry
//--------------------------------------


DECLARE_LOG_CATEGORY_EXTERN(LogNatureGameSettingRegistry, Log, Log);

#define GET_SHARED_SETTINGS_FUNCTION_PATH(FunctionOrPropertyName)							\
	MakeShared<FGameSettingDataSourceDynamic>(TArray<FString>({								\
		GET_FUNCTION_NAME_STRING_CHECKED(UNatureLocalPlayer, GetSharedSettings),				\
		GET_FUNCTION_NAME_STRING_CHECKED(UNatureSettingsShared, FunctionOrPropertyName)		\
	}))

#define GET_LOCAL_SETTINGS_FUNCTION_PATH(FunctionOrPropertyName)							\
	MakeShared<FGameSettingDataSourceDynamic>(TArray<FString>({								\
		GET_FUNCTION_NAME_STRING_CHECKED(UNatureLocalPlayer, GetLocalSettings),				\
		GET_FUNCTION_NAME_STRING_CHECKED(UNatureSettingsLocal, FunctionOrPropertyName)		\
	}))

/**
 * 
 */
UCLASS()
class UNatureGameSettingRegistry : public UGameSettingRegistry
{
	GENERATED_BODY()

public:
	UNatureGameSettingRegistry();

	static UNatureGameSettingRegistry* Get(UNatureLocalPlayer* InLocalPlayer);
	
	virtual void SaveChanges() override;

protected:
	virtual void OnInitialize(ULocalPlayer* InLocalPlayer) override;
	virtual bool IsFinishedInitializing() const override;

	UGameSettingCollection* InitializeVideoSettings(UNatureLocalPlayer* InLocalPlayer);
	// void InitializeVideoSettings_FrameRates(UGameSettingCollection* Screen, UNatureLocalPlayer* InLocalPlayer);
	// void AddPerformanceStatPage(UGameSettingCollection* Screen, UNatureLocalPlayer* InLocalPlayer);

	// UGameSettingCollection* InitializeAudioSettings(UNatureLocalPlayer* InLocalPlayer);
	UGameSettingCollection* InitializeGameplaySettings(UNatureLocalPlayer* InLocalPlayer);

	// UGameSettingCollection* InitializeMouseAndKeyboardSettings(UNatureLocalPlayer* InLocalPlayer);
	// UGameSettingCollection* InitializeGamepadSettings(UNatureLocalPlayer* InLocalPlayer);

	UPROPERTY()
	TObjectPtr<UGameSettingCollection> VideoSettings;

	UPROPERTY()
	TObjectPtr<UGameSettingCollection> AudioSettings;

	UPROPERTY()
	TObjectPtr<UGameSettingCollection> GameplaySettings;

	UPROPERTY()
	TObjectPtr<UGameSettingCollection> MouseAndKeyboardSettings;

	UPROPERTY()
	TObjectPtr<UGameSettingCollection> GamepadSettings;
};
