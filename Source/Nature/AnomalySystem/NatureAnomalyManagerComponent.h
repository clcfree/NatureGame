// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

#include "NatureAnomalyManagerComponent.generated.h"

class UNatureAnomalyComponent;

UCLASS(Blueprintable, ClassGroup = (Nature), meta = (BlueprintSpawnableComponent))
class NATURE_API UNatureAnomalyManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// 创建异常管理器组件，并关闭组件 Tick。
	UNatureAnomalyManagerComponent();

	// 管理器开始运行时的入口，目前保留给后续初始化逻辑。
	virtual void BeginPlay() override;

	// 管理器结束时清空所有异常注册缓存。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 从当前世界查找异常管理器。优先查找 GameState 上的管理器，其次遍历场景 Actor。
	UFUNCTION(BlueprintPure, Category="Anomaly", meta=(WorldContext="WorldContextObject"))
	static UNatureAnomalyManagerComponent* GetAnomalyManager(const UObject* WorldContextObject);

	// 注册异常组件，并按 ID 建立快速查找缓存。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool RegisterAnomaly(UNatureAnomalyComponent* AnomalyComponent);

	// 反注册异常组件，并移除对应的 ID 缓存。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	void UnregisterAnomaly(UNatureAnomalyComponent* AnomalyComponent);

	// 根据异常 ID 查找已注册的异常组件。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	UNatureAnomalyComponent* FindAnomalyById(FName AnomalyId) const;

	// 根据异常标签查找所有匹配的已注册异常组件。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	TArray<UNatureAnomalyComponent*> FindAnomaliesByTag(FGameplayTag AnomalyTag) const;

	// 按异常 ID 触发对应异常的全部行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool TriggerAnomalyById(FName AnomalyId);

	// 按异常 ID 停止对应异常的全部行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool StopAnomalyById(FName AnomalyId);

	// 触发所有匹配指定异常标签的异常。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool TriggerAnomaliesByTag(FGameplayTag AnomalyTag);

	// 停止所有匹配指定异常标签的异常。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool StopAnomaliesByTag(FGameplayTag AnomalyTag);

	// 在所有已注册异常中，触发匹配指定行为标签的行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool TriggerBehaviorsByTag(FGameplayTag BehaviorTag);

	// 在所有已注册异常中，停止匹配指定行为标签的行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool StopBehaviorsByTag(FGameplayTag BehaviorTag);

private:
	// 从异常组件提取用于注册表的异常 ID。
	static FName ResolveAnomalyId(const UNatureAnomalyComponent* AnomalyComponent);

private:
	// 当前已注册的异常组件列表，使用弱引用避免持有组件生命周期。
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<UNatureAnomalyComponent>> RegisteredAnomalies;

	// 按异常 ID 建立的快速查找表。只保存设置了有效 ID 的异常。
	UPROPERTY(Transient)
	TMap<FName, TWeakObjectPtr<UNatureAnomalyComponent>> RegisteredAnomaliesById;
};
