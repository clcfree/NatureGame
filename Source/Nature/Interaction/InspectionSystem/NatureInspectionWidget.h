// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Input/Reply.h"
#include "Nature/UI/NatureActivatableWidget.h"
#include "NatureInspectionWidget.generated.h"

class ANatureInspectionPreviewActor;
class UImage;
class UTextBlock;

/**
 * 检视界面 Widget，负责显示检视 RenderTarget，并把鼠标和键盘输入转发给预览 Actor。
 * Esc 关闭界面，左键拖拽物品旋转，右键重置视角，滚轮缩放。
 */
UCLASS(BlueprintType)
class NATURE_API UNatureInspectionWidget : public UNatureActivatableWidget
{
	GENERATED_BODY()

public:
	UNatureInspectionWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** 设置该 Widget 显示并控制的预览 Actor。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void SetInspectionPreview(ANatureInspectionPreviewActor* InPreviewActor);

	/** 返回当前由该 Widget 控制的预览 Actor。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	ANatureInspectionPreviewActor* GetInspectionPreview() const { return PreviewActor; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** 刷新渲染目标、图像尺寸、物品名称和描述文本。 */
	void RefreshPresentation();

	/** 持有 RenderTarget 并响应旋转/缩放输入的预览 Actor。 */
	UPROPERTY(BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<ANatureInspectionPreviewActor> PreviewActor;

	/** 显示 RenderTarget 的图像；也可以绑定一个读取 RenderTarget 的材质。 */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional), Category = "Inspection")
	TObjectPtr<UImage> PreviewImage;

	/** 可选的物品名称文本。 */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional), Category = "Inspection")
	TObjectPtr<UTextBlock> NameTextBlock;

	/** 可选的物品描述文本。 */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional), Category = "Inspection")
	TObjectPtr<UTextBlock> DescriptionTextBlock;

	/** 鼠标水平拖拽转换为 Yaw 的灵敏度。 */
	UPROPERTY(EditDefaultsOnly, Category = "Inspection")
	float RotationSensitivity = 0.18f;

	/** 鼠标垂直拖拽转换为 Pitch 的灵敏度。 */
	UPROPERTY(EditDefaultsOnly, Category = "Inspection")
	float PitchSensitivity = 0.14f;

	/** 左键是否正在捕获鼠标用于旋转物品。 */
	bool bDragging = false;
	/** 上一帧鼠标位置，用于计算拖拽增量。 */
	FVector2D LastCursorPosition = FVector2D::ZeroVector;
};
