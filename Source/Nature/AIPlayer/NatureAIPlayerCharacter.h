// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/Character.h"

#include "NatureAIPlayerCharacter.generated.h"

UCLASS(Blueprintable)
class NATURE_API ANatureAIPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// 创建 AIPlayer 角色，并配置默认 AI 自动占有策略。
	ANatureAIPlayerCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
