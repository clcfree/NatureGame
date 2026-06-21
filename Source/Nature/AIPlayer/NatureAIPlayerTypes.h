// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#include "NatureAIPlayerTypes.generated.h"

UENUM(BlueprintType)
enum class ENatureAIPlayerSpawnLocationMode : uint8
{
	// 使用挂载该生成组件的 Owner Actor 的位置生成。
	OwnerLocation UMETA(DisplayName = "Owner Location"),

	// 在 Owner 上 BoxComponent 定义的盒体范围内随机选点生成。
	RandomInBox UMETA(DisplayName = "Random In Box")
};

// 单次 AIPlayer 生成时传入的上下文数据。
USTRUCT(BlueprintType)
struct FNatureAIPlayerSpawnContext
{
	GENERATED_BODY()

	// 生成后写入 Blackboard 的目标 Actor；为空时由生成器使用默认目标。
	UPROPERTY(BlueprintReadWrite, Category="AI Player Spawn")
	TObjectPtr<AActor> TargetActor = nullptr;
};
