// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureLevelMusicComponent.h"

#include "Components/AudioComponent.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureLevelMusicComponent)

UNatureLevelMusicComponent::UNatureLevelMusicComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UNatureLevelMusicComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!bAutoPlay)
	{
		return;
	}

	if (!DefaultMusicId.IsNone() && PlayMusic(DefaultMusicId))
	{
		return;
	}

	if (const FNatureLevelMusicEntry* FirstMusicEntry = FindFirstPlayableMusicEntry())
	{
		PlayMusic(FirstMusicEntry->MusicId);
	}
}

void UNatureLevelMusicComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (bStopOnEndPlay)
	{
		StopMusic(0.0f);
	}

	Super::EndPlay(EndPlayReason);
}

bool UNatureLevelMusicComponent::PlayMusic(FName MusicId, float StartTime)
{
	const FNatureLevelMusicEntry* MusicEntry = FindMusicEntry(MusicId);
	if (!MusicEntry || !MusicEntry->Sound)
	{
		return false;
	}

	if (ActiveMusicComponent && CurrentMusicId == MusicId && ActiveMusicComponent->IsPlaying())
	{
		return true;
	}

	if (ActiveMusicComponent)
	{
		if (FadingMusicComponent)
		{
			if (UWorld* World = GetWorld())
			{
				World->GetTimerManager().ClearTimer(FadingMusicCleanupTimerHandle);
			}
			FadingMusicComponent->Stop();
			FadingMusicComponent->DestroyComponent();
		}

		FadingMusicComponent = ActiveMusicComponent;
		FadingMusicComponent->OnAudioFinished.RemoveAll(this);
		StopComponentWithFade(FadingMusicComponent, FMath::Max(DefaultCrossFadeTime, MusicEntry->FadeOutTime));
	}

	ActiveMusicComponent = CreateMusicComponent(MusicEntry->Sound);
	if (!ActiveMusicComponent)
	{
		CurrentMusicId = NAME_None;
		CurrentMusicIndex = INDEX_NONE;
		return false;
	}

	CurrentMusicId = MusicEntry->MusicId;
	CurrentMusicIndex = FindMusicEntryIndex(MusicEntry->MusicId);
	CurrentVolumeMultiplier = MusicEntry->VolumeMultiplier;

	ActiveMusicComponent->OnAudioFinished.AddDynamic(this, &ThisClass::HandleActiveMusicFinished);
	ActiveMusicComponent->FadeIn(MusicEntry->FadeInTime, CurrentVolumeMultiplier, StartTime);
	return true;
}

void UNatureLevelMusicComponent::StopMusic(float FadeOutTime)
{
	CurrentMusicId = NAME_None;
	CurrentMusicIndex = INDEX_NONE;

	if (ActiveMusicComponent)
	{
		ActiveMusicComponent->OnAudioFinished.RemoveAll(this);
		if (FadingMusicComponent)
		{
			if (UWorld* World = GetWorld())
			{
				World->GetTimerManager().ClearTimer(FadingMusicCleanupTimerHandle);
			}
			FadingMusicComponent->Stop();
			FadingMusicComponent->DestroyComponent();
		}

		FadingMusicComponent = ActiveMusicComponent;
		ActiveMusicComponent = nullptr;
		StopComponentWithFade(FadingMusicComponent, FadeOutTime);
	}
	else if (FadingMusicComponent)
	{
		StopComponentWithFade(FadingMusicComponent, FadeOutTime);
	}
}

void UNatureLevelMusicComponent::PauseMusic()
{
	if (ActiveMusicComponent)
	{
		ActiveMusicComponent->SetPaused(true);
	}
}

void UNatureLevelMusicComponent::ResumeMusic()
{
	if (ActiveMusicComponent)
	{
		ActiveMusicComponent->SetPaused(false);
	}
}

void UNatureLevelMusicComponent::SetMusicVolume(float VolumeMultiplier, float FadeTime)
{
	CurrentVolumeMultiplier = FMath::Max(0.0f, VolumeMultiplier);

	if (!ActiveMusicComponent)
	{
		return;
	}

	if (FadeTime <= 0.0f)
	{
		ActiveMusicComponent->SetVolumeMultiplier(CurrentVolumeMultiplier);
		return;
	}

	ActiveMusicComponent->AdjustVolume(FadeTime, CurrentVolumeMultiplier);
}

void UNatureLevelMusicComponent::SetMusicLoopMode(ENatureLevelMusicLoopMode NewLoopMode)
{
	MusicLoopMode = NewLoopMode;
}

bool UNatureLevelMusicComponent::IsMusicPlaying() const
{
	return ActiveMusicComponent && ActiveMusicComponent->IsPlaying();
}

const FNatureLevelMusicEntry* UNatureLevelMusicComponent::FindMusicEntry(FName MusicId) const
{
	return MusicList.FindByPredicate([MusicId](const FNatureLevelMusicEntry& Entry)
	{
		return Entry.MusicId == MusicId;
	});
}

const FNatureLevelMusicEntry* UNatureLevelMusicComponent::FindFirstPlayableMusicEntry() const
{
	return MusicList.FindByPredicate([](const FNatureLevelMusicEntry& Entry)
	{
		return !Entry.MusicId.IsNone() && Entry.Sound;
	});
}

const FNatureLevelMusicEntry* UNatureLevelMusicComponent::FindNextPlayableMusicEntry(FName MusicId) const
{
	const int32 StartIndex = FindMusicEntryIndex(MusicId);
	if (StartIndex == INDEX_NONE || MusicList.IsEmpty())
	{
		return FindFirstPlayableMusicEntry();
	}

	for (int32 Offset = 1; Offset <= MusicList.Num(); ++Offset)
	{
		const int32 CandidateIndex = (StartIndex + Offset) % MusicList.Num();
		const FNatureLevelMusicEntry& Candidate = MusicList[CandidateIndex];
		if (!Candidate.MusicId.IsNone() && Candidate.Sound)
		{
			return &Candidate;
		}
	}

	return nullptr;
}

int32 UNatureLevelMusicComponent::FindMusicEntryIndex(FName MusicId) const
{
	return MusicList.IndexOfByPredicate([MusicId](const FNatureLevelMusicEntry& Entry)
	{
		return Entry.MusicId == MusicId;
	});
}

UAudioComponent* UNatureLevelMusicComponent::CreateMusicComponent(USoundBase* Sound)
{
	AActor* Owner = GetOwner();
	if (!Owner || !Sound)
	{
		return nullptr;
	}

	UAudioComponent* AudioComponent = NewObject<UAudioComponent>(Owner);
	if (!AudioComponent)
	{
		return nullptr;
	}

	AudioComponent->bAutoActivate = false;
	AudioComponent->bAutoDestroy = false;
	AudioComponent->bAllowSpatialization = false;
	AudioComponent->SetSound(Sound);
	AudioComponent->RegisterComponent();

	if (USceneComponent* RootComponent = Owner->GetRootComponent())
	{
		AudioComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
	}

	return AudioComponent;
}

void UNatureLevelMusicComponent::HandleActiveMusicFinished()
{
	if (MusicLoopMode == ENatureLevelMusicLoopMode::Single && !CurrentMusicId.IsNone())
	{
		if (ActiveMusicComponent)
		{
			ActiveMusicComponent->Play(0.0f);
			ActiveMusicComponent->SetVolumeMultiplier(CurrentVolumeMultiplier);
		}
		return;
	}

	const FName FinishedMusicId = CurrentMusicId;
	UAudioComponent* FinishedMusicComponent = ActiveMusicComponent;
	if (FinishedMusicComponent)
	{
		FinishedMusicComponent->OnAudioFinished.RemoveAll(this);
		FinishedMusicComponent->DestroyComponent();
	}

	ActiveMusicComponent = nullptr;
	CurrentMusicId = NAME_None;
	CurrentMusicIndex = INDEX_NONE;

	if (MusicLoopMode != ENatureLevelMusicLoopMode::All)
	{
		return;
	}

	if (const FNatureLevelMusicEntry* NextMusicEntry = FindNextPlayableMusicEntry(FinishedMusicId))
	{
		PlayMusic(NextMusicEntry->MusicId);
	}
}

void UNatureLevelMusicComponent::StopComponentWithFade(UAudioComponent* AudioComponent, float FadeOutTime)
{
	if (!AudioComponent)
	{
		return;
	}

	if (FadeOutTime <= 0.0f)
	{
		AudioComponent->Stop();
		AudioComponent->DestroyComponent();
		if (AudioComponent == FadingMusicComponent)
		{
			FadingMusicComponent = nullptr;
		}
		return;
	}

	AudioComponent->FadeOut(FadeOutTime, 0.0f);

	UWorld* World = GetWorld();
	if (!World)
	{
		AudioComponent->Stop();
		AudioComponent->DestroyComponent();
		if (AudioComponent == FadingMusicComponent)
		{
			FadingMusicComponent = nullptr;
		}
		return;
	}

	World->GetTimerManager().ClearTimer(FadingMusicCleanupTimerHandle);
	World->GetTimerManager().SetTimer(
		FadingMusicCleanupTimerHandle,
		this,
		&ThisClass::ClearFadingMusicComponent,
		FadeOutTime,
		false);
}

void UNatureLevelMusicComponent::ClearFadingMusicComponent()
{
	if (!FadingMusicComponent)
	{
		return;
	}

	FadingMusicComponent->Stop();
	FadingMusicComponent->DestroyComponent();
	FadingMusicComponent = nullptr;
}
