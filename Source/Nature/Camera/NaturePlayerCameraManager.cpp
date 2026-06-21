// Copyright Epic Games, Inc. All Rights Reserved.

#include "NaturePlayerCameraManager.h"

#include "Async/TaskGraphInterfaces.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "NatureCameraComponent.h"
#include "NatureUICameraManagerComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NaturePlayerCameraManager)

class FDebugDisplayInfo;

static FName UICameraComponentName(TEXT("UICamera"));

ANaturePlayerCameraManager::ANaturePlayerCameraManager(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	DefaultFOV = NATURE_CAMERA_DEFAULT_FOV;
	ViewPitchMin = NATURE_CAMERA_DEFAULT_PITCH_MIN;
	ViewPitchMax = NATURE_CAMERA_DEFAULT_PITCH_MAX;

	UICamera = CreateDefaultSubobject<UNatureUICameraManagerComponent>(UICameraComponentName);
}

UNatureUICameraManagerComponent* ANaturePlayerCameraManager::GetUICameraComponent() const
{
	return UICamera;
}

void ANaturePlayerCameraManager::UpdateViewTarget(FTViewTarget& OutVT, float DeltaTime)
{
	// If the UI Camera is looking at something, let it have priority.
	if (UICamera->NeedsToUpdateViewTarget())
	{
		Super::UpdateViewTarget(OutVT, DeltaTime);
		UICamera->UpdateViewTarget(OutVT, DeltaTime);
		return;
	}

	Super::UpdateViewTarget(OutVT, DeltaTime);
}

void ANaturePlayerCameraManager::DisplayDebug(UCanvas* Canvas, const FDebugDisplayInfo& DebugDisplay, float& YL, float& YPos)
{
	check(Canvas);

	FDisplayDebugManager& DisplayDebugManager = Canvas->DisplayDebugManager;

	DisplayDebugManager.SetFont(GEngine->GetSmallFont());
	DisplayDebugManager.SetDrawColor(FColor::Yellow);
	DisplayDebugManager.DrawString(FString::Printf(TEXT("NaturePlayerCameraManager: %s"), *GetNameSafe(this)));

	Super::DisplayDebug(Canvas, DebugDisplay, YL, YPos);

	const APawn* Pawn = (PCOwner ? PCOwner->GetPawn() : nullptr);

	if (const UNatureCameraComponent* CameraComponent = UNatureCameraComponent::FindCameraComponent(Pawn))
	{
		CameraComponent->DrawDebug(Canvas);
	}
}

