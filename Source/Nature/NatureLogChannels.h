// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Logging/LogMacros.h"

class UObject;

NATURE_API DECLARE_LOG_CATEGORY_EXTERN(LogNature, Log, All);
NATURE_API DECLARE_LOG_CATEGORY_EXTERN(LogNatureExperience, Log, All);
NATURE_API DECLARE_LOG_CATEGORY_EXTERN(LogNatureAbilitySystem, Log, All);

NATURE_API FString GetClientServerContextString(UObject* ContextObject = nullptr);
