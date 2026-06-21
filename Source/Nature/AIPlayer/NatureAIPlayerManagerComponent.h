// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"

#include "NatureAIPlayerManagerComponent.generated.h"

class ANatureAIPlayerCharacter;
class UNatureAIPlayerDefinition;

UCLASS(Blueprintable, ClassGroup=(Nature), meta=(BlueprintSpawnableComponent))
class NATURE_API UNatureAIPlayerManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// 创建 AIPlayer 全局管理组件，并关闭组件 Tick。
	UNatureAIPlayerManagerComponent();

	// 组件结束时清空运行时注册列表。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 从当前世界查找 AIPlayer 管理器。优先 GameState，其次遍历场景 Actor。
	UFUNCTION(BlueprintPure, Category="AI Player", meta=(WorldContext="WorldContextObject"))
	static UNatureAIPlayerManagerComponent* GetAIPlayerManager(const UObject* WorldContextObject);

	// 判断全局数量限制和定义有效性是否允许继续生成。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	bool CanSpawnAIPlayer(const UNatureAIPlayerDefinition* AIPlayerDefinition) const;

	// 注册一个新生成的 AIPlayer，并监听其销毁。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	void RegisterAIPlayer(ANatureAIPlayerCharacter* AIPlayer);

	// 注销 AIPlayer，并解除销毁回调。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	void UnregisterAIPlayer(ANatureAIPlayerCharacter* AIPlayer);

	// 获取当前有效 AIPlayer 数量。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	int32 GetAliveAIPlayerCount() const;

	// 获取当前所有有效 AIPlayer。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	TArray<ANatureAIPlayerCharacter*> GetAliveAIPlayers() const;

	// 清理已经失效的弱引用。
	UFUNCTION(BlueprintCallable, Category="AI Player")
	void ClearInvalidAIPlayers();

protected:
	// AIPlayer Actor 销毁时自动注销。
	UFUNCTION()
	void HandleAIPlayerDestroyed(AActor* DestroyedActor);

protected:
	// 全局允许同时存活的 AIPlayer 数量上限。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI Player")
	int32 MaxGlobalAliveAIPlayers = 10;

	// 当前存活 AIPlayer 弱引用列表，不持有对象生命周期。
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<ANatureAIPlayerCharacter>> AliveAIPlayers;
};
