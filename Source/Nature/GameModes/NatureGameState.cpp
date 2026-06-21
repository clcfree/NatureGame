// Fill out your copyright notice in the Description page of Project Settings.

#include "NatureGameState.h"

#include "NatureExperienceManagerComponent.h"

ANatureGameState::ANatureGameState(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ExperienceManagerComponent = CreateDefaultSubobject<UNatureExperienceManagerComponent>(TEXT("ExperienceManagerComponent"));
}
