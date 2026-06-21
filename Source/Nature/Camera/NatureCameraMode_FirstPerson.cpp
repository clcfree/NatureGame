// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureCameraMode_FirstPerson.h"

#include "GameFramework/Pawn.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureCameraMode_FirstPerson)

UNatureCameraMode_FirstPerson::UNatureCameraMode_FirstPerson()
{
	// 第一人称探索默认使用略窄的视野，减少广角变形。
	FieldOfView = 78.0f;

	// 限制上下看角度，避免近乎垂直看天/看地造成穿模或不适。
	ViewPitchMin = -80.0f;
	ViewPitchMax = 80.0f;

	// 第一人称相机切换应更直接，保留少量过渡避免突兀。
	BlendTime = 0.15f;

	// 默认把相机放到更接近成人视线的位置。
	EyeOffset = FVector(8.0f, 0.0f, 18.0f);

	// 后室第一人称默认锁定 Roll，避免移动或控制器状态造成画面歪斜。
	bLockCameraRoll = true;

	// 默认关闭移动镜头晃动，保持第一人称移动稳定。
	bEnableHeadBob = false;
	BobFrequency = 8.0f;
	BobAmplitude = 0.6f;
	BobSwayAmplitude = 0.2f;
	BobTime = 0.0f;
}

void UNatureCameraMode_FirstPerson::UpdateView(float DeltaTime)
{
	// 以目标角色的视点作为第一人称相机的基础位置。
	FVector PivotLocation = GetPivotLocation();

	// 使用角色/控制器视角作为相机朝向，并限制上下看范围。
	FRotator PivotRotation = GetPivotRotation();
	PivotRotation.Pitch = FMath::ClampAngle(PivotRotation.Pitch, ViewPitchMin, ViewPitchMax);

	// 第一人称探索通常不需要画面左右倾斜。
	if (bLockCameraRoll)
	{
		PivotRotation.Roll = 0.0f;
	}

	// X/Y 偏移跟随视角旋转，Z 高度保持世界向上，避免低头时相机高度被旋转压低。
	const FVector HorizontalOffset = PivotRotation.RotateVector(FVector(EyeOffset.X, EyeOffset.Y, 0.0f));
	FVector CameraLocation = PivotLocation + HorizontalOffset + FVector::UpVector * EyeOffset.Z;

	// 可选的移动镜头晃动，默认关闭。
	if (bEnableHeadBob)
	{
		const APawn* TargetPawn = Cast<APawn>(GetTargetActor());
		const float Speed2D = TargetPawn ? TargetPawn->GetVelocity().Size2D() : 0.0f;
		const float MovementAlpha = FMath::Clamp(Speed2D / 350.0f, 0.0f, 1.0f);

		if (MovementAlpha > KINDA_SMALL_NUMBER)
		{
			BobTime += DeltaTime * BobFrequency * MovementAlpha;
		}
		else
		{
			BobTime = FMath::FInterpTo(BobTime, 0.0f, DeltaTime, 6.0f);
		}

		const float BobRadians = BobTime * 2.0f * UE_PI;
		const float VerticalBob = FMath::Sin(BobRadians) * BobAmplitude * MovementAlpha;
		const float SideBob = FMath::Sin(BobRadians * 0.5f) * BobSwayAmplitude * MovementAlpha;
		CameraLocation += PivotRotation.RotateVector(FVector(0.0f, SideBob, VerticalBob));
	}

	// 输出本帧最终相机视图。
	View.Location = CameraLocation;
	View.Rotation = PivotRotation;
	View.ControlRotation = PivotRotation;
	View.FieldOfView = FieldOfView;
}
