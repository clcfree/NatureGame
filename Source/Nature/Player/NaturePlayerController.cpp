// Fill out your copyright notice in the Description page of Project Settings.

#include "NaturePlayerController.h"

#include "AbilitySystemGlobals.h"
#include "NatureLocalPlayer.h"
#include "Nature/Camera/NaturePlayerCameraManager.h"
#include "NaturePlayerState.h"
#include "Nature/AbilitySystem/NatureAbilitySystemComponent.h"
#include "Nature/Settings/NatureSettingsShared.h"

ANaturePlayerController::ANaturePlayerController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PlayerCameraManagerClass = ANaturePlayerCameraManager::StaticClass();
}

void ANaturePlayerController::SetPlayer(UPlayer* InPlayer)
{
	Super::SetPlayer(InPlayer);
	
	// 如果以后需要从 LocalPlayer 初始化输入、存档、用户配置，可以在这里做。
	if (const UNatureLocalPlayer* NatureLocalPlayer = Cast<UNatureLocalPlayer>(InPlayer))
	{

	}
}

void ANaturePlayerController::UpdateHiddenComponents(const FVector& ViewLocation, TSet<FPrimitiveComponentId>& OutHiddenComponents)
{
	Super::UpdateHiddenComponents(ViewLocation, OutHiddenComponents);

	if (bHideViewTargetPawnNextFrame)
	{
		AActor* const ViewTargetPawn = PlayerCameraManager ? Cast<AActor>(PlayerCameraManager->GetViewTarget()) : nullptr;
		if (ViewTargetPawn)
		{
			// internal helper func to hide all the components
			auto AddToHiddenComponents = [&OutHiddenComponents](const TInlineComponentArray<UPrimitiveComponent*>& InComponents)
			{
				// add every component and all attached children
				for (UPrimitiveComponent* Comp : InComponents)
				{
					if (Comp->IsRegistered())
					{
						OutHiddenComponents.Add(Comp->GetPrimitiveSceneId());

						for (USceneComponent* AttachedChild : Comp->GetAttachChildren())
						{
							static FName NAME_NoParentAutoHide(TEXT("NoParentAutoHide"));
							UPrimitiveComponent* AttachChildPC = Cast<UPrimitiveComponent>(AttachedChild);
							if (AttachChildPC && AttachChildPC->IsRegistered() && !AttachChildPC->ComponentTags.Contains(NAME_NoParentAutoHide))
							{
								OutHiddenComponents.Add(AttachChildPC->GetPrimitiveSceneId());
							}
						}
					}
				}
			};

			//TODO Solve with an interface.  Gather hidden components or something.
			//TODO Hiding isn't awesome, sometimes you want the effect of a fade out over a proximity, needs to bubble up to designers.

			// hide pawn's components
			TInlineComponentArray<UPrimitiveComponent*> PawnComponents;
			ViewTargetPawn->GetComponents(PawnComponents);
			AddToHiddenComponents(PawnComponents);

			//// hide weapon too
			//if (ViewTargetPawn->CurrentWeapon)
			//{
			//	TInlineComponentArray<UPrimitiveComponent*> WeaponComponents;
			//	ViewTargetPawn->CurrentWeapon->GetComponents(WeaponComponents);
			//	AddToHiddenComponents(WeaponComponents);
			//}
		}

		// we consumed it, reset for next frame
		bHideViewTargetPawnNextFrame = false;
	}
}

void ANaturePlayerController::OnCameraPenetratingTarget()
{
	bHideViewTargetPawnNextFrame = true;
}

void ANaturePlayerController::PreProcessInput(const float DeltaTime, const bool bGamePaused)
{
	Super::PreProcessInput(DeltaTime, bGamePaused);
}

void ANaturePlayerController::PostProcessInput(const float DeltaTime, const bool bGamePaused)
{
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		NatureASC->ProcessAbilityInput(DeltaTime, bGamePaused);
	}

	Super::PostProcessInput(DeltaTime, bGamePaused);
}

UNatureAbilitySystemComponent* ANaturePlayerController::GetNatureAbilitySystemComponent() const
{
	const ANaturePlayerState* NaturePS = GetNaturePlayerState();
	return (NaturePS ? NaturePS->GetNatureAbilitySystemComponent() : nullptr);
}

ANaturePlayerState* ANaturePlayerController::GetNaturePlayerState() const
{
	return CastChecked<ANaturePlayerState>(PlayerState, ECastCheckedType::NullAllowed);
}

void ANaturePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
}

void ANaturePlayerController::OnUnPossess()
{
	// Make sure the pawn that is being unpossessed doesn't remain our ASC's avatar actor
	if (APawn* PawnBeingUnpossessed = GetPawn())
	{
		const APlayerState* ThePlayerState = PlayerState.Get();
		if (IsValid(ThePlayerState))
		{
			if (UAbilitySystemComponent* ASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(ThePlayerState))
			{
				if (ASC->GetAvatarActor() == PawnBeingUnpossessed)
				{
					ASC->SetAvatarActor(nullptr);
				}
			}
		}
	}

	Super::OnUnPossess();
}
