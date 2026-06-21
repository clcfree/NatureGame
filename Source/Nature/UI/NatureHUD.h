// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "NatureHUD.generated.h"

/**
 * 
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base HUD class used by this project."))
class NATURE_API ANatureHUD : public AHUD
{
	GENERATED_BODY()

public:
	ANatureHUD(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
