// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nature/Interaction/IInteractableTarget.h"
#include "Nature/Interaction/InteractionOption.h"
#include "NatureInspectableActor.generated.h"

class UGameplayAbility;
class UStaticMesh;
class UStaticMeshComponent;
class UUserWidget;

/** 可编辑的检视配置，描述物品文本、预览姿态和镜头缩放范围。 */
USTRUCT(BlueprintType)
struct NATURE_API FNatureInspectionConfig
{
	GENERATED_BODY()

	/** 检视 UI 中显示的物品名称。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	FText DisplayName;

	/** 检视 UI 中显示的物品描述。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection", meta = (MultiLine = "true"))
	FText Description;

	/** 预览网格相对检视枢轴的偏移，用于修正资源中心点不理想的问题。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	FVector PreviewOffset = FVector::ZeroVector;

	/** 物品进入检视时的基础朝向，鼠标拖拽旋转会叠加在该旋转上。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	FRotator PreviewRotation = FRotator::ZeroRotator;

	/** 预览网格缩放，用于统一不同资源在检视窗口中的视觉大小。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection", meta = (ClampMin = "0.01"))
	float PreviewScale = 1.0f;

	/** 镜头构图留白倍率；值越大，相机越远，物品在 UI 中越小。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection", meta = (ClampMin = "1.0", ClampMax = "3.0"))
	float FramingPadding = 1.65f;

	/** 鼠标滚轮允许拉近的最小距离倍率。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection", meta = (ClampMin = "0.1", ClampMax = "2.0"))
	float MinZoomMultiplier = 0.75f;

	/** 鼠标滚轮允许拉远的最大距离倍率。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection", meta = (ClampMin = "0.2", ClampMax = "4.0"))
	float MaxZoomMultiplier = 1.6f;
};

/** 启动一次检视会话所需的运行时数据。 */
USTRUCT(BlueprintType)
struct NATURE_API FNatureInspectionData
{
	GENERATED_BODY()

	/** 检视预览中显示的静态网格；为空时数据无效。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	TObjectPtr<UStaticMesh> StaticMesh = nullptr;

	/** 本次检视使用的文本、姿态和镜头配置。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	FNatureInspectionConfig Config;

	/** 是否具备启动检视所需的最小数据。 */
	bool IsValid() const
	{
		return StaticMesh != nullptr;
	}
};

/** 检视物品暴露给交互系统的提示文本、UI 和 Ability 配置。 */
USTRUCT(BlueprintType)
struct NATURE_API FNatureInspectableInteractionConfig
{
	GENERATED_BODY()

	/** 交互提示主文本。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Interaction")
	FText Text = FText::FromString(TEXT("Inspect"));

	/** 交互提示副文本。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Interaction")
	FText SubText;

	/** 该物品交互提示使用的 UI；为空时使用交互 Ability 的默认提示 UI。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Interaction")
	TSoftClassPtr<UUserWidget> WidgetClass;

	/** 触发交互时授予并激活的 GameplayAbility。 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inspection|Interaction")
	TSubclassOf<UGameplayAbility> AbilityClass;
};

/** 可被玩家交互检视的基础 Actor，提供显示网格、检视数据和交互选项。 */
UCLASS(Blueprintable)
class NATURE_API ANatureInspectableActor : public AActor, public IInteractableTarget
{
	GENERATED_BODY()

public:
	ANatureInspectableActor();

	/** 被交互扫描命中时，向交互系统提供 Inspect 选项。 */
	virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder) override;

	/** 根据 Actor 上的编辑器配置构建一次检视会话使用的数据。 */
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	FNatureInspectionData BuildInspectionData() const;

	/** 解析检视预览使用的静态网格，目前固定来自 DisplayMeshComponent。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	UStaticMesh* ResolveInspectionMesh() const;

	/** 返回场景中实际显示的静态网格组件。 */
	UFUNCTION(BlueprintPure, Category = "Inspection")
	UStaticMeshComponent* GetDisplayMeshComponent() const { return DisplayMeshComponent; }

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void PostLoad() override;

	/** 根据交互配置刷新运行时缓存的交互选项。 */
	void RefreshInteractionOption();

	/** 放在世界中的显示网格，同时作为默认检视网格来源。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<UStaticMeshComponent> DisplayMeshComponent;

	/** 物品文本、预览姿态和镜头参数配置。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection")
	FNatureInspectionConfig InspectionConfig;

	/** 交互提示文本、提示 UI 和触发 Ability 配置。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Interaction")
	FNatureInspectableInteractionConfig InteractionConfig;

	/** 运行时构建的交互选项，包含提示文本、UI 和 Ability。 */
	UPROPERTY(Transient)
	FInteractionOption InteractionOption;
};
