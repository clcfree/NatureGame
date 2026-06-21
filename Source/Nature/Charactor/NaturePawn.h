// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularPawn.h"
#include "NaturePawn.generated.h"
/**
 * 
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base pawn class used by this project."))
class NATURE_API ANaturePawn : public AModularPawn
{
	GENERATED_BODY()

public:
	ANaturePawn(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	//~AActor interface
	virtual void PreInitializeComponents() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~End of AActor interface

	//~APawn interface
	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;
	//~End of APawn interface
};
