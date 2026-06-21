// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/Actor.h"
#include "NatureAIPlayerTypes.h"

#include "NatureAIPlayerSpawnerActor.generated.h"

class UBoxComponent;
class USceneComponent;
class UNatureExperienceDefinition;
class UNatureAIPlayerSpawnerComponent;

UCLASS(Blueprintable)
class NATURE_API ANatureAIPlayerSpawnerActor : public AActor
{
	GENERATED_BODY()

public:
	// 创建带 Box 生成范围和 AIPlayer 生成组件的场景 Actor。
	ANatureAIPlayerSpawnerActor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	// 开始运行时等待 Experience 加载完成，再触发生成。
	virtual void BeginPlay() override;

	// 手动触发 AIPlayer 生成组件执行生成。
	UFUNCTION(BlueprintCallable, Category="AI Player Spawn")
	void TriggerSpawn();

protected:
	// Experience 加载完成后的回调，用于延迟一帧触发生成。
	void OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience);

	// 生成器 Actor 的根组件。
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<USceneComponent> SceneRoot = nullptr;

	// 随机生成模式使用的盒体范围。
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UBoxComponent> SpawnBox = nullptr;

	// 实际负责生成逻辑的组件。
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
	TObjectPtr<UNatureAIPlayerSpawnerComponent> AIPlayerSpawnerComponent = nullptr;
};
