// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInspectionWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Input/Events.h"
#include "Materials/MaterialInterface.h"
#include "NatureInspectionPreviewActor.h"

UNatureInspectionWidget::UNatureInspectionWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 检视界面激活期间接管鼠标输入。
	InputConfig = ENatureWidgetInputMode::Menu;
	SetIsFocusable(true);
}

void UNatureInspectionWidget::SetInspectionPreview(ANatureInspectionPreviewActor* InPreviewActor)
{
	PreviewActor = InPreviewActor;
	RefreshPresentation();
	if (PreviewActor)
	{
		PreviewActor->RequestRefreshCapture();
	}
}

void UNatureInspectionWidget::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshPresentation();
}

void UNatureInspectionWidget::NativeDestruct()
{
	PreviewActor = nullptr;
	Super::NativeDestruct();
}

void UNatureInspectionWidget::NativeOnActivated()
{
	Super::NativeOnActivated();
	SetFocus();
}

void UNatureInspectionWidget::NativeOnDeactivated()
{
	// Esc 可能在鼠标拖拽捕获期间关闭界面，因此退出时强制清理拖拽状态。
	bDragging = false;
	Super::NativeOnDeactivated();
}

FReply UNatureInspectionWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bDragging = true;
		LastCursorPosition = InMouseEvent.GetScreenSpacePosition();
		return FReply::Handled().CaptureMouse(TakeWidget()).SetUserFocus(TakeWidget(), EFocusCause::Mouse);
	}

	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton && PreviewActor)
	{
		PreviewActor->ResetView();
		return FReply::Handled().SetUserFocus(TakeWidget(), EFocusCause::Mouse);
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UNatureInspectionWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton && bDragging)
	{
		bDragging = false;
		return FReply::Handled().ReleaseMouseCapture();
	}

	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply UNatureInspectionWidget::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bDragging && PreviewActor)
	{
		const FVector2D CursorPosition = InMouseEvent.GetScreenSpacePosition();
		const FVector2D CursorDelta = CursorPosition - LastCursorPosition;
		LastCursorPosition = CursorPosition;

		PreviewActor->AddRotationInput(CursorDelta.X * RotationSensitivity, -CursorDelta.Y * PitchSensitivity);
		return FReply::Handled();
	}

	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

FReply UNatureInspectionWidget::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (PreviewActor)
	{
		PreviewActor->AddZoomInput(InMouseEvent.GetWheelDelta());
		return FReply::Handled();
	}

	return Super::NativeOnMouseWheel(InGeometry, InMouseEvent);
}

FReply UNatureInspectionWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		DeactivateWidget();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UNatureInspectionWidget::RefreshPresentation()
{
	if (!PreviewActor)
	{
		if (PreviewImage)
		{
			UObject* ExistingBrushResource = PreviewImage->GetBrush().GetResourceObject();
			if (!ExistingBrushResource || !ExistingBrushResource->IsA<UMaterialInterface>())
			{
				PreviewImage->SetBrushResourceObject(nullptr);
			}
		}
		if (NameTextBlock)
		{
			NameTextBlock->SetText(FText::GetEmpty());
		}
		if (DescriptionTextBlock)
		{
			DescriptionTextBlock->SetText(FText::GetEmpty());
		}
		return;
	}

	const FNatureInspectionData& InspectionData = PreviewActor->GetInspectionData();

	if (PreviewImage)
	{
		UTextureRenderTarget2D* RenderTarget = PreviewActor->GetRenderTarget();
		UObject* ExistingBrushResource = PreviewImage->GetBrush().GetResourceObject();
		// 如果设计师配置了材质 Brush，则保留材质；否则直接使用 RenderTarget。
		if (!ExistingBrushResource || !ExistingBrushResource->IsA<UMaterialInterface>())
		{
			PreviewImage->SetBrushResourceObject(RenderTarget);
		}

		if (RenderTarget)
		{
			PreviewImage->SetDesiredSizeOverride(FVector2D(RenderTarget->SizeX, RenderTarget->SizeY));
		}
	}

	if (NameTextBlock)
	{
		NameTextBlock->SetText(InspectionData.Config.DisplayName);
	}

	if (DescriptionTextBlock)
	{
		DescriptionTextBlock->SetText(InspectionData.Config.Description);
	}
}


