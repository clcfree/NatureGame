// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureCameraMode.h"

#include "NatureCameraMode_FirstPerson.generated.h"

/**
 * UNatureCameraMode_FirstPerson
 *
 * 面向后室/探索玩法的第一人称相机模式。
 */
UCLASS(Blueprintable)
class UNatureCameraMode_FirstPerson : public UNatureCameraMode
{
	GENERATED_BODY()

public:
	/** 初始化第一人称相机的默认视野、俯仰角限制、偏移和晃动参数。 */
	UNatureCameraMode_FirstPerson();

protected:
	/** 每帧根据目标 Pawn 的视角和位置计算最终相机视图。 */
	virtual void UpdateView(float DeltaTime) override;

protected:
	/** 相机相对角色视点的偏移。X 为前后，Y 为左右，Z 为世界向上的高度。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person")
	FVector EyeOffset;

	/** 是否锁定 Roll 轴，开启后画面不会左右歪斜。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person")
	bool bLockCameraRoll;

	/** 是否启用移动时的轻微程序化镜头晃动。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person|Head Bob")
	bool bEnableHeadBob;

	/** 镜头晃动的频率，数值越高晃动越快。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person|Head Bob", Meta = (EditCondition = "bEnableHeadBob", ClampMin = "0.0"))
	float BobFrequency;

	/** 镜头上下晃动的幅度。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person|Head Bob", Meta = (EditCondition = "bEnableHeadBob", ClampMin = "0.0"))
	float BobAmplitude;

	/** 镜头左右轻微摆动的幅度。 */
	UPROPERTY(EditDefaultsOnly, Category = "First Person|Head Bob", Meta = (EditCondition = "bEnableHeadBob", ClampMin = "0.0"))
	float BobSwayAmplitude;

	/** 镜头晃动的内部时间累积值，只在运行时使用。 */
	UPROPERTY(Transient)
	float BobTime;
};
