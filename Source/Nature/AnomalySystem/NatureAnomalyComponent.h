// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

#include "NatureAnomalyComponent.generated.h"

class UNatureAnomalyBehavior;
class UNatureAnomalyManagerComponent;
class UNatureExperienceDefinition;

UCLASS(Blueprintable, ClassGroup = (Nature), meta = (BlueprintSpawnableComponent))
class NATURE_API UNatureAnomalyComponent : public UActorComponent
{
	GENERATED_BODY()

	// 允许管理器直接更新注册状态，避免把内部状态开放给外部系统。
	friend class UNatureAnomalyManagerComponent;

public:
	// 创建异常组件，并关闭组件 Tick。
	UNatureAnomalyComponent();

	// 初始化异常行为，并在 Experience 加载完成后注册到异常管理器。
	virtual void BeginPlay() override;

	// 组件结束时从异常管理器反注册，清理运行时注册状态。
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// 获取该异常的唯一 ID，用于管理器按 ID 查找和触发。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	FName GetAnomalyId() const { return AnomalyId; }

	// 获取该异常的分类标签，用于批量查找和触发同类异常。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	FGameplayTag GetAnomalyTag() const { return AnomalyTag; }

	// 判断当前组件是否已经成功注册到异常管理器。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	bool IsRegisteredWithAnomalyManager() const { return bRegisteredWithAnomalyManager; }

	// 获取当前配置的有效异常行为列表。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	TArray<UNatureAnomalyBehavior*> GetBehaviors() const;

	// 触发该异常下的全部行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool TriggerBehaviors();

	// 停止该异常下的全部行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool StopBehaviors();

	// 只触发匹配指定行为标签的行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool TriggerBehaviorsByTag(FGameplayTag BehaviorTag);

	// 只停止匹配指定行为标签的行为。
	UFUNCTION(BlueprintCallable, Category="Anomaly")
	bool StopBehaviorsByTag(FGameplayTag BehaviorTag);

protected:
	// 由异常管理器调用，用来同步当前注册的管理器引用和注册标记。
	void SetRegisteredAnomalyManager(UNatureAnomalyManagerComponent* AnomalyManager);

	// Experience 加载完成后的回调，此时再尝试注册异常，保证 GameState 相关组件已就绪。
	void OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience);

	// 查找当前世界里的异常管理器，并把自身注册进去。
	void RegisterWithAnomalyManager();

	// 将自身传给所有行为对象，建立行为到组件的运行时归属关系。
	void InitializeBehaviors();

	// 异常唯一 ID。非 None 时，管理器可以通过 ID 精确查找该异常。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly")
	FName AnomalyId = NAME_None;

	// 异常分类标签。用于按类型批量查找、触发或停止异常。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly")
	FGameplayTag AnomalyTag;

	// 该异常拥有的行为列表。每个行为负责一个具体效果，例如换 Mesh、播放音乐等。
	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly, Category="Anomaly")
	TArray<TObjectPtr<UNatureAnomalyBehavior>> Behaviors;

	// 当前注册到的异常管理器弱引用，不持有管理器生命周期。
	UPROPERTY(Transient)
	TWeakObjectPtr<UNatureAnomalyManagerComponent> RegisteredAnomalyManager;

	// 是否已经注册到异常管理器。触发/停止行为前会检查该状态。
	UPROPERTY(Transient)
	bool bRegisteredWithAnomalyManager = false;
};
