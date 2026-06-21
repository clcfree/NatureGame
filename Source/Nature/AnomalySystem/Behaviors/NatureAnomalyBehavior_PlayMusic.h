// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Nature/AnomalySystem/NatureAnomalyBehavior.h"

#include "NatureAnomalyBehavior_PlayMusic.generated.h"

class UAudioComponent;
class USoundBase;

UCLASS(BlueprintType, Blueprintable, DefaultToInstanced, EditInlineNew)
class NATURE_API UNatureAnomalyBehavior_PlayMusic : public UNatureAnomalyBehavior
{
	GENERATED_BODY()

protected:
	// 异常触发时创建音频组件并播放配置的音乐。
	virtual void OnAnomalyTriggered_Implementation() override;

	// 异常停止时停止音乐，并在淡出结束后销毁音频组件。
	virtual void OnAnomalyStopped_Implementation() override;

private:
	// 创建并注册运行时音频组件，挂到拥有异常组件的 Actor 上。
	UAudioComponent* CreateAudioComponent();

	// 销毁运行时音频组件，并清理延迟销毁计时器。
	void DestroyAudioComponent();

private:
	// 异常触发时播放的音乐资源。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USoundBase> Music = nullptr;

	// 音乐淡入时间。为 0 时直接播放。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FadeInTime = 0.0f;

	// 音乐淡出时间。为 0 时直接停止并销毁音频组件。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float FadeOutTime = 0.0f;

	// 播放音乐时使用的音量倍率。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true", ClampMin="0.0"))
	float VolumeMultiplier = 1.0f;

	// 是否允许音频使用空间化效果。
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Anomaly", meta=(AllowPrivateAccess="true"))
	bool bAllowSpatialization = false;

	// 运行时创建的音频组件。
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> AudioComponent = nullptr;

	// 淡出结束后延迟销毁音频组件的计时器。
	FTimerHandle DestroyAudioComponentTimerHandle;
};
