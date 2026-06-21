// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/AnomalySystem/NatureAnomalyBehavior.h"

#include "NatureAnomalyBehavior_ChangeStaticMesh.generated.h"

class UStaticMesh;
class UStaticMeshComponent;

UCLASS(BlueprintType, Blueprintable, DefaultToInstanced, EditInlineNew)
class NATURE_API UNatureAnomalyBehavior_ChangeStaticMesh : public UNatureAnomalyBehavior
{
	GENERATED_BODY()

protected:
	// 异常触发时，将目标 StaticMeshComponent 的 Mesh 替换为异常 Mesh。
	virtual void OnAnomalyTriggered_Implementation() override;

	// 异常停止时，根据配置恢复目标 StaticMeshComponent 的原始 Mesh。
	virtual void OnAnomalyStopped_Implementation() override;

private:
	// 查找并缓存需要被替换 Mesh 的 StaticMeshComponent。
	UStaticMeshComponent* ResolveTargetMeshComponent();

private:
	// 目标 StaticMeshComponent 的组件名。为空时使用 Owner 上找到的第一个 StaticMeshComponent。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true"))
	FName TargetComponentName = NAME_None;

	// 异常触发后要替换成的 Mesh。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMesh> AnomalyMesh = nullptr;

	// 异常停止时是否恢复触发前的原始 Mesh。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true"))
	bool bRestoreOriginalMeshOnStop = true;

	// 缓存解析到的目标 Mesh 组件，避免每次触发都重新遍历组件。
	UPROPERTY(Transient)
	TWeakObjectPtr<UStaticMeshComponent> CachedTargetMeshComponent;

	// 触发异常前记录的原始 Mesh，用于停止时恢复。
	UPROPERTY(Transient)
	TObjectPtr<UStaticMesh> OriginalMesh = nullptr;
};
