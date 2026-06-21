// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInspectionPreviewActor.h"

#include "Components/SceneCaptureComponent2D.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h"

ANatureInspectionPreviewActor::ANatureInspectionPreviewActor()
{
	PrimaryActorTick.bCanEverTick = false;
	SetActorEnableCollision(false);

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	PreviewPivot = CreateDefaultSubobject<USceneComponent>(TEXT("PreviewPivot"));
	PreviewPivot->SetupAttachment(SceneRoot);

	PreviewMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMesh"));
	PreviewMeshComponent->SetupAttachment(PreviewPivot);
	PreviewMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PreviewMeshComponent->SetGenerateOverlapEvents(false);
	PreviewMeshComponent->SetCastShadow(false);

	SceneCaptureComponent = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCapture"));
	SceneCaptureComponent->SetupAttachment(SceneRoot);
	SceneCaptureComponent->SetRelativeRotation(FRotator::ZeroRotator);
	// 只捕获预览网格，避免 RenderTarget 混入真实游戏世界内容。
	SceneCaptureComponent->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
	SceneCaptureComponent->bCaptureEveryFrame = false;
	SceneCaptureComponent->bCaptureOnMovement = false;
	SceneCaptureComponent->FOVAngle = CameraFOV;
}

void ANatureInspectionPreviewActor::BeginPlay()
{
	Super::BeginPlay();
	EnsureRenderTarget();
	RequestRefreshCapture();
}

void ANatureInspectionPreviewActor::ApplyInspectionData(const FNatureInspectionData& InInspectionData)
{
	InspectionData = InInspectionData;
	EnsureRenderTarget();
	CurrentZoomMultiplier = FMath::Clamp(1.0f, InspectionData.Config.MinZoomMultiplier, FMath::Max(InspectionData.Config.MaxZoomMultiplier, InspectionData.Config.MinZoomMultiplier));
	CurrentYaw = 0.0f;
	CurrentPitch = 0.0f;

	// 先应用网格数据再计算构图，确保相机使用新模型的 bounds。
	RefreshPreviewMesh();
	ApplyPivotRotation();
	RefreshCameraDistance();
	RequestWarmupCaptures();
}

void ANatureInspectionPreviewActor::AddRotationInput(float DeltaYaw, float DeltaPitch)
{
	if (!InspectionData.IsValid())
	{
		return;
	}

	CurrentYaw += DeltaYaw;
	CurrentPitch = FMath::Clamp(CurrentPitch + DeltaPitch, -80.0f, 80.0f);
	ApplyPivotRotation();
	RequestRefreshCapture();
}

void ANatureInspectionPreviewActor::AddZoomInput(float ZoomStep)
{
	if (!InspectionData.IsValid())
	{
		return;
	}

	CurrentZoomMultiplier = FMath::Clamp(
		CurrentZoomMultiplier - ZoomStep * ZoomStepMultiplier,
		InspectionData.Config.MinZoomMultiplier,
		InspectionData.Config.MaxZoomMultiplier);

	RefreshCameraDistance();
	RequestRefreshCapture();
}

void ANatureInspectionPreviewActor::ResetView()
{
	if (!InspectionData.IsValid())
	{
		return;
	}

	CurrentZoomMultiplier = FMath::Clamp(1.0f, InspectionData.Config.MinZoomMultiplier, FMath::Max(InspectionData.Config.MaxZoomMultiplier, InspectionData.Config.MinZoomMultiplier));
	CurrentYaw = 0.0f;
	CurrentPitch = 0.0f;
	ApplyPivotRotation();
	RefreshCameraDistance();
	RequestRefreshCapture();
}

void ANatureInspectionPreviewActor::EnsureRenderTarget()
{
	if (!RenderTarget && SceneCaptureComponent)
	{
		RenderTarget = Cast<UTextureRenderTarget2D>(SceneCaptureComponent->TextureTarget);
	}

	if (RenderTarget)
	{
		// 蓝图版本的预览 Actor 可能已经在 SceneCapture 上配置了 RenderTarget。
		if (SceneCaptureComponent && SceneCaptureComponent->TextureTarget != RenderTarget)
		{
			SceneCaptureComponent->TextureTarget = RenderTarget;
		}
		return;
	}

	RenderTarget = NewObject<UTextureRenderTarget2D>(this, TEXT("InspectionRenderTarget"));
	RenderTarget->RenderTargetFormat = ETextureRenderTargetFormat::RTF_RGBA16f;
	RenderTarget->ClearColor = FLinearColor::Black;
	RenderTarget->InitAutoFormat(RenderTargetSize, RenderTargetSize);
	RenderTarget->UpdateResourceImmediate(true);

	if (SceneCaptureComponent)
	{
		SceneCaptureComponent->TextureTarget = RenderTarget;
	}
}

void ANatureInspectionPreviewActor::RefreshPreviewMesh()
{
	if (!PreviewMeshComponent)
	{
		return;
	}

	PreviewMeshComponent->SetStaticMesh(InspectionData.StaticMesh);
	PreviewMeshComponent->SetRelativeLocation(InspectionData.Config.PreviewOffset);
	PreviewMeshComponent->SetRelativeRotation(FRotator::ZeroRotator);
	PreviewMeshComponent->SetRelativeScale3D(FVector(FMath::Max(InspectionData.Config.PreviewScale, 0.01f)));
	PreviewMeshComponent->SetVisibility(InspectionData.IsValid(), true);
	PreviewMeshComponent->SetHiddenInGame(!InspectionData.IsValid(), true);
	PreviewMeshComponent->UpdateBounds();
}

void ANatureInspectionPreviewActor::RefreshCameraDistance()
{
	if (!SceneCaptureComponent)
	{
		return;
	}

	if (!InspectionData.IsValid() || !PreviewMeshComponent || !PreviewMeshComponent->GetStaticMesh())
	{
		BaseCameraDistance = 160.0f;
		SceneCaptureComponent->SetRelativeLocation(FVector(-BaseCameraDistance, 0.0f, 0.0f));
		return;
	}

	const FBoxSphereBounds MeshBounds = PreviewMeshComponent->CalcBounds(PreviewMeshComponent->GetComponentTransform());
	// 使用最大轴向范围作为半径，确保细长或高大的模型也能放入方形 RenderTarget。
	const float Radius = FMath::Max(
		FMath::Max3(MeshBounds.BoxExtent.X, MeshBounds.BoxExtent.Y, MeshBounds.BoxExtent.Z),
		MinObjectRadius) * InspectionData.Config.FramingPadding;
	const float HalfFOVRadians = FMath::DegreesToRadians(SceneCaptureComponent->FOVAngle * 0.5f);

	BaseCameraDistance = Radius / FMath::Max(FMath::Tan(HalfFOVRadians), UE_SMALL_NUMBER);
	SceneCaptureComponent->SetRelativeLocation(FVector(-BaseCameraDistance * CurrentZoomMultiplier, 0.0f, 0.0f));
}

void ANatureInspectionPreviewActor::RequestRefreshCapture()
{
	if (bCaptureRefreshQueued)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		RefreshCapture();
		return;
	}

	bCaptureRefreshQueued = true;
	// 延迟到下一帧捕获，确保网格、材质和渲染状态变更已经生效。
	World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ANatureInspectionPreviewActor::RefreshCapture));
}

void ANatureInspectionPreviewActor::RequestWarmupCaptures()
{
	// 新切换的网格可能需要几帧才能让材质和渲染状态稳定。
	PendingWarmupCaptureCount = FMath::Max(PendingWarmupCaptureCount, 2);
	RequestRefreshCapture();
}

void ANatureInspectionPreviewActor::RefreshCapture()
{
	bCaptureRefreshQueued = false;

	if (!SceneCaptureComponent)
	{
		return;
	}

	EnsureRenderTarget();
	SceneCaptureComponent->ShowOnlyComponents.Empty();

	if (PreviewMeshComponent && InspectionData.IsValid())
	{
		SceneCaptureComponent->ShowOnlyComponents.Add(PreviewMeshComponent);
	}

	SceneCaptureComponent->CaptureScene();

	if (PendingWarmupCaptureCount > 0)
	{
		--PendingWarmupCaptureCount;
		RequestRefreshCapture();
	}
}

void ANatureInspectionPreviewActor::ApplyPivotRotation()
{
	if (!PreviewPivot)
	{
		return;
	}

	const FRotator BaseRotation = InspectionData.Config.PreviewRotation;
	PreviewPivot->SetRelativeRotation(FRotator(BaseRotation.Pitch + CurrentPitch, BaseRotation.Yaw + CurrentYaw, BaseRotation.Roll));
}


