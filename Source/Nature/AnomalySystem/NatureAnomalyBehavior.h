// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "NatureAnomalyComponent.h"
#include "UObject/Object.h"

#include "NatureAnomalyBehavior.generated.h"

class UNatureAnomalyBehaviorComponent;
class UWorld;

/**
 * Base tagged behavior object executed by UNatureAnomalyBehaviorComponent.
 */
UCLASS(Abstract, BlueprintType, Blueprintable, DefaultToInstanced, EditInlineNew)
class NATURE_API UNatureAnomalyBehavior : public UObject
{
	GENERATED_BODY()

public:
	// 从所属异常组件获取 World，使行为对象可以使用计时器、生成对象等世界相关功能。
	virtual UWorld* GetWorld() const override;

	// 获取行为标签，用于只触发或停止某一类行为。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	FGameplayTag GetAnomalyTag() const { return AnomalyTag; }

	// 判断该行为当前是否处于激活状态。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	bool IsActive() const { return bActive; }	

	// 获取拥有该行为的异常组件。
	UFUNCTION(BlueprintPure, Category="Anomaly")
	UNatureAnomalyComponent* GetOwningAnomalyComponent() const { return OwningComponent.Get(); }

	// 初始化行为，记录所属异常组件。
	void InitializeAnomaly(UNatureAnomalyComponent* InOwningComponent);

	// 触发行为。已激活时不会重复触发。
	bool TriggerAnomaly();

	// 停止行为。未激活时不会重复停止。
	bool StopAnomaly();

protected:
	// 行为被触发时执行的具体效果，子类或蓝图可重写。
	UFUNCTION(BlueprintNativeEvent, Category="Anomaly")
	void OnAnomalyTriggered();
	virtual void OnAnomalyTriggered_Implementation();

	// 行为被停止时执行的还原或清理逻辑，子类或蓝图可重写。
	UFUNCTION(BlueprintNativeEvent, Category="Anomaly")
	void OnAnomalyStopped();
	virtual void OnAnomalyStopped_Implementation();

protected:
	// 行为标签。管理器或异常组件可根据该标签批量触发/停止行为。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly")
	FGameplayTag AnomalyTag;

private:
	// 所属异常组件弱引用，不持有组件生命周期。
	UPROPERTY(Transient)
	TWeakObjectPtr<UNatureAnomalyComponent> OwningComponent;

	// 行为当前是否已经激活，防止重复触发或重复停止。
	UPROPERTY(Transient)
	bool bActive = false;
};
