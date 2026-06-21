// Copyright Epic Games, Inc. All Rights Reserved.

#include "NaturePerformanceSettings.h"

#include "Engine/PlatformSettingsManager.h"
#include "Misc/EnumRange.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NaturePerformanceSettings)

//////////////////////////////////////////////////////////////////////

UNaturePlatformSpecificRenderingSettings::UNaturePlatformSpecificRenderingSettings()
{
	MobileFrameRateLimits.Append({ 20, 30, 45, 60, 90, 120 });
}

const UNaturePlatformSpecificRenderingSettings* UNaturePlatformSpecificRenderingSettings::Get()
{
	UNaturePlatformSpecificRenderingSettings* Result = UPlatformSettingsManager::Get().GetSettingsForPlatform<ThisClass>();
	check(Result);
	return Result;
}

//////////////////////////////////////////////////////////////////////

UNaturePerformanceSettings::UNaturePerformanceSettings()
{
	PerPlatformSettings.Initialize(UNaturePlatformSpecificRenderingSettings::StaticClass());

	CategoryName = TEXT("Game");

	DesktopFrameRateLimits.Append({ 30, 60, 120, 144, 160, 165, 180, 200, 240, 360 });

	// Default to all stats are allowed
	// FNaturePerformanceStatGroup& StatGroup = UserFacingPerformanceStats.AddDefaulted_GetRef();
	// for (ENatureDisplayablePerformanceStat PerfStat : TEnumRange<ENatureDisplayablePerformanceStat>())
	// {
	// 	StatGroup.AllowedStats.Add(PerfStat);
	// }
}

