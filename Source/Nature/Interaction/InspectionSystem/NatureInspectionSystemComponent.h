// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "NatureInspectableActor.h"
#include "NatureInspectionSystemComponent.generated.h"

class ANatureInspectionPreviewActor;
class UCommonActivatableWidget;
class UNatureInspectionWidget;

/** 检视开始或结束时广播；true 表示进入检视，false 表示退出检视。 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FNatureInspectionStateChangedSignature, bool, bIsInspecting);

/** 管理一次检视会话：创建预览 Actor、打开 UI、切换输入状态，并在结束时统一清理。 */
UCLASS(ClassGroup = (Interaction), meta = (BlueprintSpawnableComponent))
class NATURE_API UNatureInspectionSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNatureInspectionSystemComponent();

	/** 从可检视 Actor 启动检视。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	bool StartInspectionFromInspectableActor(ANatureInspectableActor* InspectableActor);

	/** 将普通 Actor 转为 ANatureInspectableActor，并尝试启动检视。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	bool StartInspectionFromActor(AActor* TargetActor);

	/** 直接使用已构建好的检视数据启动检视。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	bool StartInspectionFromData(const FNatureInspectionData& InspectionData);

	/** 主动结束当前检视会话。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void StopInspection();

	/** 当前是否同时拥有有效的预览 Actor 和检视 UI。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	bool IsInspecting() const;

	/** 当前会话使用的预览 Actor。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	ANatureInspectionPreviewActor* GetPreviewActor() const { return PreviewActor; }

	/** 当前会话打开的检视 UI。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	UNatureInspectionWidget* GetInspectionWidget() const { return InspectionWidget; }

	/** 检视状态变化事件。 */
	UPROPERTY(BlueprintAssignable, Category = "Inspection")
	FNatureInspectionStateChangedSignature OnInspectionStateChanged;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** 找到负责显示 UI 和管理输入的本地玩家控制器。 */
	APlayerController* ResolvePlayerController() const;
	/** 确保预览 Actor 已生成。 */
	bool EnsurePreviewActor();
	/** 确保检视 UI 已推入 CommonUI 层级。 */
	bool EnsureInspectionWidget();
	/** 清理 UI、预览 Actor 和输入状态。 */
	void CleanupInspectionSession();
	/** UI 自己关闭时回调到组件，统一走清理逻辑。 */
	void HandleInspectionWidgetDeactivated();
	/** 进入检视前缓存玩家输入状态，并开启鼠标交互。 */
	void CacheInputState(APlayerController* PlayerController);
	/** 退出检视时恢复进入前的输入状态。 */
	void RestoreInputState(APlayerController* PlayerController);

	/** 预览 Actor 类型；通常指定到包含 RT_Inspect 配置的蓝图类。 */
	UPROPERTY(EditDefaultsOnly, Category = "Inspection")
	TSubclassOf<ANatureInspectionPreviewActor> PreviewActorClass;

	/** 打开的检视 UI 类型。 */
	UPROPERTY(EditDefaultsOnly, Category = "Inspection")
	TSubclassOf<UNatureInspectionWidget> InspectionWidgetClass;

	/** CommonUI 层级标签，决定检视 UI 被推到哪个 UI Layer。 */
	UPROPERTY(EditDefaultsOnly, Category = "Inspection", meta = (Categories = "UI.Layer"))
	FGameplayTag WidgetLayerTag;

	/** 当前会话中的预览 Actor 实例。 */
	UPROPERTY(BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<ANatureInspectionPreviewActor> PreviewActor;

	/** 当前会话中的 UI 实例。 */
	UPROPERTY(BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<UNatureInspectionWidget> InspectionWidget;

	/** 进入检视前 PlayerController 的鼠标显示状态。 */
	bool bCachedShowMouseCursor = false;
	/** 进入检视前 PlayerController 的点击事件状态。 */
	bool bCachedEnableClickEvents = false;
	/** 进入检视前 PlayerController 的鼠标悬停事件状态。 */
	bool bCachedEnableMouseOverEvents = false;
	/** 是否已经缓存过输入状态，避免重复覆盖。 */
	bool bHasCachedInputState = false;
	/** 防止 UI 关闭回调和主动 StopInspection 互相递归清理。 */
	bool bCleanupInProgress = false;
};
