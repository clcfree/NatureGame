// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/ActorComponent.h"
#include "TimerManager.h"

#include "NatureLevelMusicComponent.generated.h"

class UAudioComponent;
class USoundBase;

UENUM(BlueprintType)
enum class ENatureLevelMusicLoopMode : uint8
{
	None,
	Single,
	All
};

USTRUCT(BlueprintType)
struct FNatureLevelMusicEntry
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	FName MusicId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	TObjectPtr<USoundBase> Sound = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music", meta = (ClampMin = "0.0"))
	float VolumeMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music", meta = (ClampMin = "0.0"))
	float FadeInTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music", meta = (ClampMin = "0.0"))
	float FadeOutTime = 1.0f;
};

UCLASS(ClassGroup = (Audio), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class NATURE_API UNatureLevelMusicComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UNatureLevelMusicComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category = "Music")
	bool PlayMusic(FName MusicId, float StartTime = 0.0f);

	UFUNCTION(BlueprintCallable, Category = "Music")
	void StopMusic(float FadeOutTime = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Music")
	void PauseMusic();

	UFUNCTION(BlueprintCallable, Category = "Music")
	void ResumeMusic();

	UFUNCTION(BlueprintCallable, Category = "Music")
	void SetMusicVolume(float VolumeMultiplier, float FadeTime = 0.5f);

	UFUNCTION(BlueprintCallable, Category = "Music")
	void SetMusicLoopMode(ENatureLevelMusicLoopMode NewLoopMode);

	UFUNCTION(BlueprintPure, Category = "Music")
	ENatureLevelMusicLoopMode GetMusicLoopMode() const { return MusicLoopMode; }

	UFUNCTION(BlueprintPure, Category = "Music")
	FName GetCurrentMusicId() const { return CurrentMusicId; }

	UFUNCTION(BlueprintPure, Category = "Music")
	bool IsMusicPlaying() const;

protected:
	const FNatureLevelMusicEntry* FindMusicEntry(FName MusicId) const;
	const FNatureLevelMusicEntry* FindFirstPlayableMusicEntry() const;
	const FNatureLevelMusicEntry* FindNextPlayableMusicEntry(FName MusicId) const;
	int32 FindMusicEntryIndex(FName MusicId) const;
	UAudioComponent* CreateMusicComponent(USoundBase* Sound);

	UFUNCTION()
	void HandleActiveMusicFinished();

	void StopComponentWithFade(UAudioComponent* AudioComponent, float FadeOutTime);
	void ClearFadingMusicComponent();

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	TArray<FNatureLevelMusicEntry> MusicList;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	FName DefaultMusicId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	bool bAutoPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	bool bStopOnEndPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music", meta = (ClampMin = "0.0"))
	float DefaultCrossFadeTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Music")
	ENatureLevelMusicLoopMode MusicLoopMode = ENatureLevelMusicLoopMode::Single;

private:
	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> ActiveMusicComponent;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> FadingMusicComponent;

	FTimerHandle FadingMusicCleanupTimerHandle;
	FName CurrentMusicId;
	int32 CurrentMusicIndex = INDEX_NONE;
	float CurrentVolumeMultiplier = 1.0f;
};
