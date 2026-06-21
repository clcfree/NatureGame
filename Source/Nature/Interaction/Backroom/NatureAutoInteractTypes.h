// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureAutoInteractTypes.generated.h"

UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ENatureAutoInteractTriggerMode : uint8
{
	None = 0 UMETA(Hidden),
	Focus = 1 << 0,
	Touch = 1 << 1,
	Standing = 1 << 2,
	Any = Focus | Touch | Standing UMETA(Hidden)
};

ENUM_CLASS_FLAGS(ENatureAutoInteractTriggerMode);
