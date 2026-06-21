// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"

#include "NatureAIPlayerDefinition.generated.h"

class ANatureAIPlayerAIController;
class ANatureAIPlayerCharacter;
class UBehaviorTree;
class UBlackboardData;

UCLASS(BlueprintType, Const)
class NATURE_API UNatureAIPlayerDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// 检查该定义是否至少配置了可生成的 AIPlayer Character 类。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	bool IsValidDefinition() const;

	// 要生成的 AIPlayer 角色类。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player")
	TSubclassOf<ANatureAIPlayerCharacter> AIPlayerCharacterClass;

	// 生成后使用的 AIController 类。为空时使用 Character 自身配置。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player")
	TSubclassOf<ANatureAIPlayerAIController> AIPlayerControllerClass;

	// AI 激活时运行的行为树。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	TObjectPtr<UBehaviorTree> BehaviorTree = nullptr;

	// 行为树使用的 Blackboard 资源。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	TObjectPtr<UBlackboardData> BlackboardAsset = nullptr;

	// Blackboard 中保存目标 Actor 的 Key 名称。为空时运行时回退为 TargetActor。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	FName TargetActorBlackboardKeyName = TEXT("TargetActor");

	// 默认行走速度。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player")
	float WalkSpeed = 250.0f;
};
