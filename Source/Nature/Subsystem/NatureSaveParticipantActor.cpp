// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureSaveParticipantActor.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureSaveParticipantActor)

ANatureSaveParticipantActor::ANatureSaveParticipantActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

FString ANatureSaveParticipantActor::GetResolvedNatureSaveId() const
{
	return !SaveId.IsEmpty() ? SaveId : GetPathName();
}

bool ANatureSaveParticipantActor::CanBeSaved_Implementation() const
{
	return bSaveParticipantEnabled;
}

FString ANatureSaveParticipantActor::GetNatureSaveId_Implementation() const
{
	return GetResolvedNatureSaveId();
}

bool ANatureSaveParticipantActor::ShouldSaveTransform_Implementation() const
{
	return bSaveActorTransform;
}

void ANatureSaveParticipantActor::OnNaturePreSave_Implementation()
{
}

void ANatureSaveParticipantActor::OnNaturePostLoad_Implementation()
{
}
