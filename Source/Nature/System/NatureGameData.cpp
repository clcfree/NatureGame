// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameData.h"
#include "NatureAssetManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameData)

UNatureGameData::UNatureGameData()
{
}

const UNatureGameData& UNatureGameData::UNatureGameData::Get()
{
	return UNatureAssetManager::Get().GetGameData();
}
