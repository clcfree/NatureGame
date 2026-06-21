// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "NatureAIPlayerTypes.h"

#include "NatureAIPlayerSpawnerComponent.generated.h"

class ANatureAIPlayerCharacter;
class UNatureAIPlayerDefinition;

UCLASS(Blueprintable, ClassGroup=(Nature), meta=(BlueprintSpawnableComponent))
class NATURE_API UNatureAIPlayerSpawnerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// 创建生成组件，并关闭组件 Tick。
	UNatureAIPlayerSpawnerComponent();

	// 使用默认上下文生成 AIPlayer。
	UFUNCTION(BlueprintCallable, Category="AI Player Spawn")
	bool SpawnAIPlayer();

	// 使用指定上下文生成 AIPlayer，可覆盖目标 Actor。
	UFUNCTION(BlueprintCallable, Category="AI Player Spawn")
	bool SpawnAIPlayerWithContext(const FNatureAIPlayerSpawnContext& Context);

	// 判断当前定义、数量限制和全局管理器是否允许继续生成。
	UFUNCTION(BlueprintCallable, Category="AI Player Spawn")
	bool CanSpawn() const;

	// 获取该生成组件当前仍然存活的 AIPlayer 数量。
	UFUNCTION(BlueprintCallable, Category="AI Player Spawn")
	int32 GetAliveSpawnedAIPlayerCount() const;

protected:
	// 按配置的位置模式计算最终生成 Transform。
	bool ResolveSpawnTransform(FTransform& OutTransform) const;

	// 使用 Owner Actor 的 Transform 作为生成 Transform。
	bool ResolveOwnerLocation(FTransform& OutTransform) const;

	// 从 Owner 的 BoxComponent 内随机选择生成位置。
	bool ResolveRandomInBox(FTransform& OutTransform) const;

	// 将候选位置投射到 NavMesh；不要求 NavMesh 时直接返回原位置。
	bool ProjectToNavMesh(const FVector& InLocation, FVector& OutLocation) const;

	// 执行实际 Spawn，并完成控制器、管理器和销毁回调注册。
	ANatureAIPlayerCharacter* SpawnAIPlayerInternal(const FTransform& SpawnTransform, const FNatureAIPlayerSpawnContext& Context);

	// 初始化生成后的移动速度、默认控制器和 AI 行为。
	void InitializeSpawnedAIPlayer(ANatureAIPlayerCharacter* AIPlayer, const FNatureAIPlayerSpawnContext& Context);

	// 获取默认目标 Actor，当前使用本地 0 号玩家 Pawn。
	AActor* GetDefaultTargetActor() const;

	// 读取 AIPlayerDefinition 类的默认对象作为运行时配置。
	const UNatureAIPlayerDefinition* GetAIPlayerDefinition() const;

	// 已生成 AIPlayer 销毁时从本组件记录中移除。
	UFUNCTION()
	void HandleSpawnedAIPlayerDestroyed(AActor* DestroyedActor);

protected:
	// AIPlayer 生成配置资产类，定义角色类、控制器、行为树等参数。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player Spawn")
	TSubclassOf<UNatureAIPlayerDefinition> AIPlayerDefinition;

	// 生成位置模式，决定使用 Owner 位置还是 BoxComponent 随机范围。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player Spawn")
	ENatureAIPlayerSpawnLocationMode LocationMode = ENatureAIPlayerSpawnLocationMode::OwnerLocation;

	// 每次触发生成时尝试生成的 AIPlayer 数量。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player Spawn", meta=(ClampMin="1"))
	int32 SpawnCount = 1;

	// 是否要求生成位置必须能投射到 NavMesh 上。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player Spawn")
	bool bRequireNavMesh = true;

	// 该生成组件最多允许同时存活的 AIPlayer 数量。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player Spawn", meta=(ClampMin="1"))
	int32 MaxAliveFromThisSpawner = 1;

	// 该组件生成过且仍可能存活的 AIPlayer 弱引用列表。
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<ANatureAIPlayerCharacter>> SpawnedAIPlayers;
};
