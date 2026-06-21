// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerDefinition.h"

#include "NatureAIPlayerCharacter.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerDefinition)

bool UNatureAIPlayerDefinition::IsValidDefinition() const
{
	// 第一版只强制要求 CharacterClass；Controller、BehaviorTree 可以留给蓝图或上层配置决定。
	return AIPlayerCharacterClass != nullptr;
}
