// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInspectionSystemComponent.h"

#include "CommonActivatableWidget.h"
#include "CommonUIExtensions.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "NativeGameplayTags.h"
#include "NatureInspectableActor.h"
#include "NatureInspectionPreviewActor.h"
#include "NatureInspectionWidget.h"
#include "TimerManager.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_UI_LAYER_MENU, "UI.Layer.Menu");

UNatureInspectionSystemComponent::UNatureInspectionSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PreviewActorClass = ANatureInspectionPreviewActor::StaticClass();
	InspectionWidgetClass = UNatureInspectionWidget::StaticClass();
	WidgetLayerTag = TAG_UI_LAYER_MENU;
}

bool UNatureInspectionSystemComponent::StartInspectionFromInspectableActor(ANatureInspectableActor* InspectableActor)
{
	// 可检视 Actor 持有编辑器配置，检视系统只消费运行时数据。
	return InspectableActor ? StartInspectionFromData(InspectableActor->BuildInspectionData()) : false;
}

bool UNatureInspectionSystemComponent::StartInspectionFromActor(AActor* TargetActor)
{
	return StartInspectionFromInspectableActor(Cast<ANatureInspectableActor>(TargetActor));
}

bool UNatureInspectionSystemComponent::StartInspectionFromData(const FNatureInspectionData& InspectionData)
{
	if (!InspectionData.IsValid())
	{
		return false;
	}

	if (!EnsurePreviewActor() || !EnsureInspectionWidget())
	{
		return false;
	}

	// 先应用预览数据，再让 Widget 刷新图像和文本。
	PreviewActor->ApplyInspectionData(InspectionData);
	InspectionWidget->SetInspectionPreview(PreviewActor);

	OnInspectionStateChanged.Broadcast(true);
	return true;
}

void UNatureInspectionSystemComponent::StopInspection()
{
	CleanupInspectionSession();
}

bool UNatureInspectionSystemComponent::IsInspecting() const
{
	return PreviewActor != nullptr && InspectionWidget != nullptr;
}

void UNatureInspectionSystemComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CleanupInspectionSession();
	Super::EndPlay(EndPlayReason);
}

APlayerController* UNatureInspectionSystemComponent::ResolvePlayerController() const
{
	if (APlayerController* PlayerController = Cast<APlayerController>(GetOwner()))
	{
		return PlayerController;
	}

	if (const APawn* PawnOwner = Cast<APawn>(GetOwner()))
	{
		return Cast<APlayerController>(PawnOwner->GetController());
	}

	const AActor* Owner = GetOwner();
	// 兼容挂在辅助 Actor 上的组件：尝试从 InstigatorController 找到玩家控制器。
	return Owner ? Cast<APlayerController>(Owner->GetInstigatorController()) : nullptr;
}

bool UNatureInspectionSystemComponent::EnsurePreviewActor()
{
	if (PreviewActor)
	{
		return true;
	}

	if (!PreviewActorClass)
	{
		return false;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = GetOwner();
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	// 预览 Actor 是离屏渲染辅助对象，不应该被世界碰撞阻止生成。
	PreviewActor = World->SpawnActor<ANatureInspectionPreviewActor>(PreviewActorClass, FTransform::Identity, SpawnParameters);
	return PreviewActor != nullptr;
}

bool UNatureInspectionSystemComponent::EnsureInspectionWidget()
{
	if (InspectionWidget)
	{
		return true;
	}

	APlayerController* PlayerController = ResolvePlayerController();
	if (!PlayerController || !InspectionWidgetClass)
	{
		return false;
	}

	const ULocalPlayer* LocalPlayer = UCommonUIExtensions::GetLocalPlayerFromController(PlayerController);
	if (!LocalPlayer)
	{
		return false;
	}

	// 推入 CommonUI 前先缓存输入状态，因为 Widget 激活会改变输入模式和鼠标状态。
	CacheInputState(PlayerController);

	UCommonActivatableWidget* AddedWidget = UCommonUIExtensions::PushContentToLayer_ForPlayer(LocalPlayer, WidgetLayerTag, InspectionWidgetClass);
	InspectionWidget = Cast<UNatureInspectionWidget>(AddedWidget);
	if (!InspectionWidget)
	{
		RestoreInputState(PlayerController);
		return false;
	}

	// Esc、返回操作或蓝图主动关闭都统一走同一套清理流程。
	InspectionWidget->OnDeactivated().AddUObject(this, &UNatureInspectionSystemComponent::HandleInspectionWidgetDeactivated);
	return true;
}

void UNatureInspectionSystemComponent::CleanupInspectionSession()
{
	if (bCleanupInProgress)
	{
		return;
	}

	bCleanupInProgress = true;
	const bool bHadActiveSession = PreviewActor != nullptr || InspectionWidget != nullptr || bHasCachedInputState;

	if (InspectionWidget)
	{
		// 主动关闭 UI 前先移除回调，避免递归清理。
		InspectionWidget->OnDeactivated().RemoveAll(this);
		if (InspectionWidget->IsActivated())
		{
			InspectionWidget->DeactivateWidget();
		}
		InspectionWidget = nullptr;
	}

	if (PreviewActor)
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
	}

	if (APlayerController* PlayerController = ResolvePlayerController())
	{
		RestoreInputState(PlayerController);
	}

	if (bHadActiveSession)
	{
		OnInspectionStateChanged.Broadcast(false);
	}
	bCleanupInProgress = false;
}

void UNatureInspectionSystemComponent::HandleInspectionWidgetDeactivated()
{
	CleanupInspectionSession();
}

void UNatureInspectionSystemComponent::CacheInputState(APlayerController* PlayerController)
{
	if (!PlayerController || bHasCachedInputState)
	{
		return;
	}

	bCachedShowMouseCursor = PlayerController->bShowMouseCursor;
	bCachedEnableClickEvents = PlayerController->bEnableClickEvents;
	bCachedEnableMouseOverEvents = PlayerController->bEnableMouseOverEvents;
	bHasCachedInputState = true;

	// 菜单输入需要显示鼠标，并开启点击/悬停事件来支持拖拽、缩放和重置。
	PlayerController->SetShowMouseCursor(true);
	PlayerController->bEnableClickEvents = true;
	PlayerController->bEnableMouseOverEvents = true;
}

void UNatureInspectionSystemComponent::RestoreInputState(APlayerController* PlayerController)
{
	if (!PlayerController || !bHasCachedInputState)
	{
		return;
	}

	const bool bRestoreShowMouseCursor = bCachedShowMouseCursor;
	const bool bRestoreEnableClickEvents = bCachedEnableClickEvents;
	const bool bRestoreEnableMouseOverEvents = bCachedEnableMouseOverEvents;
	const bool bRestoreGameOnlyInput = !bCachedShowMouseCursor;

	// 先立即恢复一次，保证普通退出能在同一帧恢复输入。
	PlayerController->SetShowMouseCursor(bCachedShowMouseCursor);
	PlayerController->bEnableClickEvents = bCachedEnableClickEvents;
	PlayerController->bEnableMouseOverEvents = bCachedEnableMouseOverEvents;
	if (bRestoreGameOnlyInput)
	{
		FInputModeGameOnly InputMode;
		InputMode.SetConsumeCaptureMouseDown(false);
		PlayerController->SetInputMode(InputMode);
		PlayerController->FlushPressedKeys();
	}

	if (UWorld* World = GetWorld())
	{
		TWeakObjectPtr<APlayerController> WeakPlayerController(PlayerController);
		// CommonUI 可能在 Widget 关闭后再次应用输入配置，因此下一帧再恢复一次以覆盖该时序。
		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this,
			[WeakPlayerController, bRestoreShowMouseCursor, bRestoreEnableClickEvents, bRestoreEnableMouseOverEvents, bRestoreGameOnlyInput]()
			{
				APlayerController* DeferredPlayerController = WeakPlayerController.Get();
				if (!DeferredPlayerController)
				{
					return;
				}

				DeferredPlayerController->SetShowMouseCursor(bRestoreShowMouseCursor);
				DeferredPlayerController->bEnableClickEvents = bRestoreEnableClickEvents;
				DeferredPlayerController->bEnableMouseOverEvents = bRestoreEnableMouseOverEvents;
				if (bRestoreGameOnlyInput)
				{
					FInputModeGameOnly InputMode;
					InputMode.SetConsumeCaptureMouseDown(false);
					DeferredPlayerController->SetInputMode(InputMode);
					DeferredPlayerController->FlushPressedKeys();
				}
			}));
	}

	bHasCachedInputState = false;
}


