// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureSettingsLocal.h"
#include "Engine/Engine.h"
#include "Framework/Application/SlateApplication.h"
#include "Engine/World.h"
#include "Misc/App.h"
#include "CommonInputSubsystem.h"
#include "GenericPlatform/GenericPlatformFramePacer.h"
#include "Performance/LatencyMarkerModule.h"
#include "ICommonUIModule.h"
#include "CommonUISettings.h"
#include "Widgets/Layout/SSafeZone.h"
#include "Performance/NaturePerformanceSettings.h"
#include "DeviceProfiles/DeviceProfileManager.h"
#include "DeviceProfiles/DeviceProfile.h"
#include "HAL/PlatformFramePacer.h"
#include "Performance/NaturePerformanceStatTypes.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureSettingsLocal)




//////////////////////////////////////////////////////////////////////

FNatureScalabilitySnapshot::FNatureScalabilitySnapshot()
{
	static_assert(sizeof(Scalability::FQualityLevels) == 88, "This function may need to be updated to account for new members");

	Qualities.ResolutionQuality = -1.0f;
	Qualities.ViewDistanceQuality = -1;
	Qualities.AntiAliasingQuality = -1;
	Qualities.ShadowQuality = -1;
	Qualities.GlobalIlluminationQuality = -1;
	Qualities.ReflectionQuality = -1;
	Qualities.PostProcessQuality = -1;
	Qualities.TextureQuality = -1;
	Qualities.EffectsQuality = -1;
	Qualities.FoliageQuality = -1;
	Qualities.ShadingQuality = -1;
}


//////////////////////////////////////////////////////////////////////

UNatureSettingsLocal::UNatureSettingsLocal()
{
	// if (!HasAnyFlags(RF_ClassDefaultObject) && FSlateApplication::IsInitialized())
	// {
	// 	OnApplicationActivationStateChangedHandle = FSlateApplication::Get().OnApplicationActivationStateChanged().AddUObject(this, &ThisClass::OnAppActivationStateChanged);
	// }
	//
	// bEnableScalabilitySettings = UNaturePlatformSpecificRenderingSettings::Get()->bSupportsGranularVideoQualitySettings;

	SetToDefaults();
}

UNatureSettingsLocal* UNatureSettingsLocal::Get()
{
	return GEngine ? CastChecked<UNatureSettingsLocal>(GEngine->GetGameUserSettings()) : nullptr;
}

void UNatureSettingsLocal::ApplyScalabilitySettings()
{
	Scalability::SetQualityLevels(ScalabilityQuality);
}

int32 UNatureSettingsLocal::GetMaxSupportedOverallQualityLevel() const
{
		return 3;
}