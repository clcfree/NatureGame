// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Nature/Camera/NatureCameraAssistInterface.h"
#include "CommonPlayerController.h"
#include "ModularPlayerController.h"
#include "NaturePlayerState.h"
#include "NaturePlayerController.generated.h"

/**
 * 
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base player controller class used by this project."))
class  ANaturePlayerController : public ACommonPlayerController, public INatureCameraAssistInterface
{
	GENERATED_BODY()

public:
	ANaturePlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	//~AController interface
	NATURE_API virtual void OnPossess(APawn* InPawn) override;
	NATURE_API virtual void OnUnPossess() override;
	//~End of AController interface

	
	UFUNCTION(BlueprintCallable, Category = "Nature|PlayerController")
	NATURE_API ANaturePlayerState* GetNaturePlayerState() const;

	UFUNCTION(BlueprintCallable, Category = "Nature|PlayerController")
	NATURE_API UNatureAbilitySystemComponent* GetNatureAbilitySystemComponent() const;
	
	//~APlayerController interface
	NATURE_API virtual void SetPlayer(UPlayer* InPlayer) override;
	NATURE_API virtual void UpdateHiddenComponents(const FVector& ViewLocation, TSet<FPrimitiveComponentId>& OutHiddenComponents) override;
	NATURE_API virtual void PreProcessInput(const float DeltaTime, const bool bGamePaused) override;
	NATURE_API virtual void PostProcessInput(const float DeltaTime, const bool bGamePaused) override;
	//~End of APlayerController interface
	
	//~INatureCameraAssistInterface interface
	NATURE_API virtual void OnCameraPenetratingTarget() override;
	//~End of INatureCameraAssistInterface interface
protected:
	bool bHideViewTargetPawnNextFrame = false;	
};
