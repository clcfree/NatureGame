// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NatureInspectableActor.h"
#include "NatureInspectionPreviewActor.generated.h"

class USceneCaptureComponent2D;
class USceneComponent;
class UStaticMeshComponent;
class UTextureRenderTarget2D;

/**
 * 检视 UI 使用的离屏预览 Actor。
 * 它持有隐藏的预览网格、用于鼠标旋转的枢轴，以及渲染到 UI RenderTarget 的 SceneCapture2D。
 */
UCLASS(BlueprintType)
class NATURE_API ANatureInspectionPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	ANatureInspectionPreviewActor();

	/** 应用新的检视数据，并刷新网格、相机距离、旋转和 SceneCapture。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void ApplyInspectionData(const FNatureInspectionData& InInspectionData);

	/** 根据鼠标拖拽输入旋转预览物品；DeltaYaw 控制水平旋转，DeltaPitch 控制俯仰旋转。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void AddRotationInput(float DeltaYaw, float DeltaPitch);

	/** 根据鼠标滚轮输入调整预览相机距离。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void AddZoomInput(float ZoomStep);

	/** 将旋转和缩放恢复到当前物品的初始构图。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void ResetView();

	/** 返回当前正在展示的检视数据。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	const FNatureInspectionData& GetInspectionData() const { return InspectionData; }

	/** 返回 SceneCapture 输出的 RenderTarget，通常由 UI 图像或材质读取。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	UTextureRenderTarget2D* GetRenderTarget() const { return RenderTarget; }

	/** 当前是否有有效物品可供预览。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	bool HasValidItem() const { return InspectionData.IsValid(); }

	/** 请求一次 SceneCapture；同一帧内的重复请求会被合并。 */
	void RequestRefreshCapture();

protected:
	virtual void BeginPlay() override;

	/** 确保 SceneCapture 有可用 RenderTarget，优先复用蓝图或组件中已配置的目标。 */
	void EnsureRenderTarget();
	/** 将检视数据同步到预览 StaticMeshComponent。 */
	void RefreshPreviewMesh();
	/** 根据模型 bounds、FOV 和留白倍率计算相机距离。 */
	void RefreshCameraDistance();
	/** 换网格后额外捕获几帧，避免材质或渲染状态尚未稳定。 */
	void RequestWarmupCaptures();
	/** 执行真正的 SceneCapture，并按需继续调度 warmup 捕获。 */
	void RefreshCapture();
	/** 应用基础旋转和鼠标拖拽旋转到预览枢轴。 */
	void ApplyPivotRotation();

	/** 预览 Actor 的根组件。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<USceneComponent> SceneRoot;

	/** 预览物品的旋转枢轴，旋转物品时不移动相机。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<USceneComponent> PreviewPivot;

	/** 被 SceneCapture 捕获的预览网格。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<UStaticMeshComponent> PreviewMeshComponent;

	/** 只捕获 PreviewMeshComponent，并输出到 RenderTarget。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComponent;

	/** UI 使用的渲染目标；可在蓝图中指定 RT_Inspect，未指定时运行时创建。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<UTextureRenderTarget2D> RenderTarget;

	/** 动态创建 RenderTarget 时使用的分辨率。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection", meta = (ClampMin = "64"))
	int32 RenderTargetSize = 512;

	/** 预览相机视野角度，用于物品构图。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection", meta = (ClampMin = "10.0", ClampMax = "90.0"))
	float CameraFOV = 35.0f;

	/** 每格鼠标滚轮改变的距离倍率。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection", meta = (ClampMin = "0.01"))
	float ZoomStepMultiplier = 0.12f;

	/** 计算相机距离时采用的最小物体半径，避免很小的模型贴得过近。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection", meta = (ClampMin = "0.01"))
	float MinObjectRadius = 12.0f;

	/** 当前会话中的物品、文本和预览配置。 */
	UPROPERTY(BlueprintReadOnly, Category = "Inspection")
	FNatureInspectionData InspectionData;

	/** 基于物体 bounds 计算出的基础相机距离，尚未叠加用户缩放。 */
	float BaseCameraDistance = 160.0f;
	/** 当前鼠标滚轮缩放倍率。 */
	float CurrentZoomMultiplier = 1.0f;
	/** 当前鼠标拖拽累计的水平旋转。 */
	float CurrentYaw = 0.0f;
	/** 当前鼠标拖拽累计的俯仰旋转。 */
	float CurrentPitch = 0.0f;
	/** 是否已经有一次延迟捕获排队，用于合并重复刷新请求。 */
	bool bCaptureRefreshQueued = false;
	/** 换物品后还需要额外捕获的帧数。 */
	int32 PendingWarmupCaptureCount = 0;
};
