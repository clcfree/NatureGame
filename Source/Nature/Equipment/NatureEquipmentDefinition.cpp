// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureEquipmentDefinition.h"
#include "NatureEquipmentInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureEquipmentDefinition)

UNatureEquipmentDefinition::UNatureEquipmentDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InstanceType = UNatureEquipmentInstance::StaticClass();
}

