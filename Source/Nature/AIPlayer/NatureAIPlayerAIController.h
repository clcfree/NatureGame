// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "AIController.h"

#include "NatureAIPlayerAIController.generated.h"

class ANatureAIPlayerCharacter;
class UNatureAIPlayerDefinition;

UCLASS(Blueprintable)
class NATURE_API ANatureAIPlayerAIController : public AAIController
{
	GENERATED_BODY()

public:
	// 创建 AIPlayer 专用 AIController。
	ANatureAIPlayerAIController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 按定义初始化 Blackboard、目标 Actor 和行为树。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	void InitializeAIPlayerAI(ANatureAIPlayerCharacter* AIPlayerCharacter, const UNatureAIPlayerDefinition* AIPlayerDefinition, AActor* TargetActor);

	// 将目标 Actor 写入指定 Blackboard Key。Key 为空时使用 TargetActor。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	void SetTargetActor(AActor* TargetActor, FName BlackboardKeyName);
};
