// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAnomalyBehavior_PlayMusic.h"

#include "Components/AudioComponent.h"
#include "GameFramework/Actor.h"
#include "Nature/AnomalySystem/NatureAnomalyComponent.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAnomalyBehavior_PlayMusic)

void UNatureAnomalyBehavior_PlayMusic::OnAnomalyTriggered_Implementation()
{
	// 没有配置音乐资源时，行为不执行。
	if (!Music)
	{
		return;
	}

	// 音频组件按需创建，避免未触发异常时占用运行时组件。
	if (!AudioComponent)
	{
		AudioComponent = CreateAudioComponent();
	}

	if (!AudioComponent)
	{
		return;
	}

	if (FadeInTime > 0.0f)
	{
		// 配置了淡入时间时，使用 FadeIn 处理播放和音量过渡。
		AudioComponent->FadeIn(FadeInTime, VolumeMultiplier);
	}
	else
	{
		// 没有淡入时直接设置音量并播放。
		AudioComponent->SetVolumeMultiplier(VolumeMultiplier);
		AudioComponent->Play();
	}
}

void UNatureAnomalyBehavior_PlayMusic::OnAnomalyStopped_Implementation()
{
	// 没有运行中的音频组件时，无需停止。
	if (!AudioComponent)
	{
		return;
	}

	if (FadeOutTime > 0.0f)
	{
		// 淡出后再销毁组件，避免声音被立即切断。
		AudioComponent->FadeOut(FadeOutTime, 0.0f);
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				DestroyAudioComponentTimerHandle,
				this,
				&ThisClass::DestroyAudioComponent,
				FadeOutTime,
				false);
		}
		else
		{
			// 拿不到 World 时无法设置计时器，只能立即清理。
			DestroyAudioComponent();
		}
		return;
	}

	// 没有淡出时直接停止并销毁运行时组件。
	AudioComponent->Stop();
	DestroyAudioComponent();
}

UAudioComponent* UNatureAnomalyBehavior_PlayMusic::CreateAudioComponent()
{
	// 音频组件挂在拥有异常组件的 Actor 上，方便跟随 Actor 生命周期。
	const UNatureAnomalyComponent* OwningAnomalyComponent = GetOwningAnomalyComponent();
	AActor* Owner = OwningAnomalyComponent ? OwningAnomalyComponent->GetOwner() : nullptr;
	if (!Owner || !Music)
	{
		return nullptr;
	}

	UAudioComponent* NewAudioComponent = NewObject<UAudioComponent>(Owner);
	if (!NewAudioComponent)
	{
		return nullptr;
	}

	// 运行时创建的组件需要手动注册，且不自动播放、不自动销毁。
	NewAudioComponent->bAutoActivate = false;
	NewAudioComponent->bAutoDestroy = false;
	NewAudioComponent->bAllowSpatialization = bAllowSpatialization;
	NewAudioComponent->SetSound(Music);
	NewAudioComponent->RegisterComponent();

	if (USceneComponent* RootComponent = Owner->GetRootComponent())
	{
		// 附加到根组件，让空间化音频跟随拥有者移动。
		NewAudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	}

	return NewAudioComponent;
}

void UNatureAnomalyBehavior_PlayMusic::DestroyAudioComponent()
{
	// 如果之前设置过淡出销毁计时器，销毁前先清掉。
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(DestroyAudioComponentTimerHandle);
	}

	// 组件是运行时创建的，异常结束后主动销毁并清空引用。
	if (AudioComponent)
	{
		AudioComponent->DestroyComponent();
		AudioComponent = nullptr;
	}
}
