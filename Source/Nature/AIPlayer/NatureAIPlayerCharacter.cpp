// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerCharacter.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerCharacter)

ANatureAIPlayerCharacter::ANatureAIPlayerCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 放置到场景或运行时生成时都允许自动创建 AIController。
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}
