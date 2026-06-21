// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/GameUserSettings.h"
#include "InputCoreTypes.h"

#include "NatureSettingsLocal.generated.h"

enum class ECommonInputType : uint8;
enum class ENatureDisplayablePerformanceStat : uint8;
enum class ENatureStatDisplayMode : uint8;

class UNatureLocalPlayer;
class UObject;

USTRUCT()
struct FNatureScalabilitySnapshot
{
	GENERATED_BODY()

	FNatureScalabilitySnapshot();

	Scalability::FQualityLevels Qualities;
	bool bActive = false;
	bool bHasOverrides = false;
};

/**
 * UNatureSettingsLocal
 */
UCLASS()
class UNatureSettingsLocal : public UGameUserSettings
{
	GENERATED_BODY()

public:

	UNatureSettingsLocal();

	static UNatureSettingsLocal* Get();
	
	int32 GetMaxSupportedOverallQualityLevel() const;
	/** Apply just the quality scalability settings */
	void ApplyScalabilitySettings();
	// //~UObject interface
	// virtual void BeginDestroy() override;
	//~End of UObject interface
};
