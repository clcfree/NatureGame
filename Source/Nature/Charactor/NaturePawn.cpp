// Fill out your copyright notice in the Description page of Project Settings.

#include "NaturePawn.h"

ANaturePawn::ANaturePawn(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ANaturePawn::PreInitializeComponents()
{
	Super::PreInitializeComponents();
}

void ANaturePawn::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ANaturePawn::PossessedBy(AController* NewController)
{

	Super::PossessedBy(NewController);
}

void ANaturePawn::UnPossessed()
{
	Super::UnPossessed();
}