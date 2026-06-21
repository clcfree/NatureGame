// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureUICameraManagerComponent.h"

#include "GameFramework/HUD.h"
#include "GameFramework/PlayerController.h"
#include "NaturePlayerCameraManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureUICameraManagerComponent)

class AActor;
class FDebugDisplayInfo;

UNatureUICameraManagerComponent* UNatureUICameraManagerComponent::GetComponent(APlayerController* PC)
{
	if (PC != nullptr)
	{
		if (ANaturePlayerCameraManager* PCCamera = Cast<ANaturePlayerCameraManager>(PC->PlayerCameraManager))
		{
			return PCCamera->GetUICameraComponent();
		}
	}

	return nullptr;
}

UNatureUICameraManagerComponent::UNatureUICameraManagerComponent()
{
	bWantsInitializeComponent = true;

	if (!HasAnyFlags(RF_ClassDefaultObject))
	{
		// Register "showdebug" hook.
		if (!IsRunningDedicatedServer())
		{
			AHUD::OnShowDebugInfo.AddUObject(this, &ThisClass::OnShowDebugInfo);
		}
	}
}

void UNatureUICameraManagerComponent::InitializeComponent()
{
	Super::InitializeComponent();
}

void UNatureUICameraManagerComponent::SetViewTarget(AActor* InViewTarget, FViewTargetTransitionParams TransitionParams)
{
	TGuardValue<bool> UpdatingViewTargetGuard(bUpdatingViewTarget, true);

	ViewTarget = InViewTarget;
	CastChecked<ANaturePlayerCameraManager>(GetOwner())->SetViewTarget(ViewTarget, TransitionParams);
}

bool UNatureUICameraManagerComponent::NeedsToUpdateViewTarget() const
{
	return false;
}

void UNatureUICameraManagerComponent::UpdateViewTarget(struct FTViewTarget& OutVT, float DeltaTime)
{
}

void UNatureUICameraManagerComponent::OnShowDebugInfo(AHUD* HUD, UCanvas* Canvas, const FDebugDisplayInfo& DisplayInfo, float& YL, float& YPos)
{
}
