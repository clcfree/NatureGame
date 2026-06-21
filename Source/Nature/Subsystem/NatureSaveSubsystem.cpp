// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureSaveSubsystem.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"
#include "Nature/NatureLogChannels.h"
#include "NatureSaveParticipantInterface.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "TimerManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureSaveSubsystem)

namespace NatureSave
{
	class FSaveGameArchive final : public FObjectAndNameAsStringProxyArchive
	{
	public:
		explicit FSaveGameArchive(FArchive& InInnerArchive)
			: FObjectAndNameAsStringProxyArchive(InInnerArchive, true)
		{
			ArIsSaveGame = true;
			ArNoDelta = true;
		}
	};

	static FString GetActorSaveId(AActor* Actor)
	{
		check(Actor);

		FString SaveId = INatureSaveParticipantInterface::Execute_GetNatureSaveId(Actor);
		if (SaveId.IsEmpty())
		{
			SaveId = Actor->GetPathName();
		}

		return SaveId;
	}

	static bool CanActorBeSaved(AActor* Actor)
	{
		check(Actor);

		const UFunction* CanBeSavedFunction = Actor->FindFunction(GET_FUNCTION_NAME_CHECKED(INatureSaveParticipantInterface, CanBeSaved));
		if (!CanBeSavedFunction || CanBeSavedFunction->GetOuterUClass() == UNatureSaveParticipantInterface::StaticClass())
		{
			// UE 5.7 generates a false default for the BlueprintNativeEvent body here.
			// Keep save participants opt-out unless a class explicitly overrides the event.
			return true;
		}

		return INatureSaveParticipantInterface::Execute_CanBeSaved(Actor);
	}
}

void UNatureSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	LastPlayTimeUpdateUtc = FDateTime::UtcNow();
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::HandlePostLoadMap);
}

void UNatureSaveSubsystem::Deinitialize()
{
	FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

	PendingLoadedSave = nullptr;
	RemainingRestoreAttempts = 0;

	Super::Deinitialize();
}

bool UNatureSaveSubsystem::SaveRunGame(UObject* WorldContextObject, ENatureSaveReason SaveReason)
{
	return SaveGameByType(WorldContextObject, ENatureSaveType::Run, SaveReason);
}

bool UNatureSaveSubsystem::SaveAutoGame(UObject* WorldContextObject, ENatureSaveReason SaveReason)
{
	return SaveGameByType(WorldContextObject, ENatureSaveType::Auto, SaveReason);
}

bool UNatureSaveSubsystem::QuickSave(UObject* WorldContextObject)
{
	return SaveGameByType(WorldContextObject, ENatureSaveType::Quick, ENatureSaveReason::QuickSave);
}

bool UNatureSaveSubsystem::LoadRunGame(UObject* WorldContextObject)
{
	return LoadGameByType(WorldContextObject, ENatureSaveType::Run);
}

bool UNatureSaveSubsystem::LoadAutoGame(UObject* WorldContextObject)
{
	return LoadGameByType(WorldContextObject, ENatureSaveType::Auto, ENatureSaveReason::AutoCheckpoint);
}

bool UNatureSaveSubsystem::QuickLoad(UObject* WorldContextObject)
{
	return LoadGameByType(WorldContextObject, ENatureSaveType::Quick, ENatureSaveReason::QuickSave);
}

bool UNatureSaveSubsystem::ContinueGame(UObject* WorldContextObject)
{
	ENatureSaveType ContinueSaveType = ENatureSaveType::Run;
	if (!TryGetContinueSaveType(ContinueSaveType))
	{
		return false;
	}

	return ContinueSaveType == ENatureSaveType::Auto
		? LoadGameByType(WorldContextObject, ContinueSaveType, ENatureSaveReason::ContinueFallback)
		: LoadGameByType(WorldContextObject, ContinueSaveType);
}

bool UNatureSaveSubsystem::DoesSaveExist(ENatureSaveType SaveType) const
{
	return UGameplayStatics::DoesSaveGameExist(GetSlotNameForType(SaveType), UserIndex);
}

bool UNatureSaveSubsystem::DeleteSave(ENatureSaveType SaveType)
{
	return UGameplayStatics::DeleteGameInSlot(GetSlotNameForType(SaveType), UserIndex);
}

void UNatureSaveSubsystem::ResetRuntimeState(bool bDeleteExistingSlots, bool bDeleteQuickSave)
{
	PendingLoadedSave = nullptr;
	RemainingRestoreAttempts = 0;
	CurrentCheckpointId = NAME_None;
	AccumulatedPlayTimeSeconds = 0.0;
	LastPlayTimeUpdateUtc = FDateTime::UtcNow();

	if (bDeleteExistingSlots)
	{
		DeleteSave(ENatureSaveType::Run);
		DeleteSave(ENatureSaveType::Auto);
	}

	if (bDeleteQuickSave)
	{
		DeleteSave(ENatureSaveType::Quick);
	}
}

void UNatureSaveSubsystem::BeginNewRun()
{
	CurrentCheckpointId = NAME_None;
	AccumulatedPlayTimeSeconds = 0.0;
	LastPlayTimeUpdateUtc = FDateTime::UtcNow();
	PendingLoadedSave = nullptr;
	RemainingRestoreAttempts = 0;
}

void UNatureSaveSubsystem::SetCurrentCheckpointId(FName CheckpointId)
{
	CurrentCheckpointId = CheckpointId;
}

FName UNatureSaveSubsystem::GetCurrentCheckpointId() const
{
	return CurrentCheckpointId;
}

FString UNatureSaveSubsystem::GetSlotNameForType(ENatureSaveType SaveType) const
{
	switch (SaveType)
	{
	case ENatureSaveType::Run:
		return RunSlotName;
	case ENatureSaveType::Auto:
		return AutoSlotName;
	case ENatureSaveType::Quick:
		return QuickSlotName;
	default:
		return RunSlotName;
	}
}

FNatureSaveSlotInfo UNatureSaveSubsystem::GetSaveSlotInfo(ENatureSaveType SaveType) const
{
	FNatureSaveSlotInfo SlotInfo;
	SlotInfo.SaveType = SaveType;
	SlotInfo.SlotName = GetSlotNameForType(SaveType);
	SlotInfo.bExists = DoesSaveExist(SaveType);

	if (!SlotInfo.bExists)
	{
		return SlotInfo;
	}

	if (const UNatureRuntimeSaveGame* SaveGameObject = Cast<UNatureRuntimeSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotInfo.SlotName, UserIndex)))
	{
		SlotInfo.SaveReason = SaveGameObject->SaveReason;
		SlotInfo.SavedLevel = SaveGameObject->SavedLevel;
		SlotInfo.CheckpointId = SaveGameObject->CurrentCheckpointId;
		SlotInfo.SavedAtUtc = SaveGameObject->SavedAtUtc;
		SlotInfo.TotalPlayTimeSeconds = SaveGameObject->TotalPlayTimeSeconds;
		SlotInfo.SaveFormatVersion = SaveGameObject->SaveFormatVersion;
	}

	return SlotInfo;
}

bool UNatureSaveSubsystem::SaveGameByType(UObject* WorldContextObject, ENatureSaveType SaveType, ENatureSaveReason SaveReason)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World)
	{
		OnSaveFinished.Broadcast(SaveType, false);
		return false;
	}

	UpdatePlayTime();

	UNatureRuntimeSaveGame* SaveGameObject = Cast<UNatureRuntimeSaveGame>(UGameplayStatics::CreateSaveGameObject(UNatureRuntimeSaveGame::StaticClass()));
	if (!SaveGameObject)
	{
		OnSaveFinished.Broadcast(SaveType, false);
		return false;
	}

	SaveGameObject->SlotName = GetSlotNameForType(SaveType);
	SaveGameObject->SaveType = SaveType;
	SaveGameObject->SaveReason = SaveReason;
	SaveGameObject->SaveFormatVersion = CurrentSaveFormatVersion;
	SaveGameObject->SavedLevel = GetCurrentLevelPath(World);
	SaveGameObject->CurrentCheckpointId = CurrentCheckpointId;
	SaveGameObject->SavedAtUtc = FDateTime::UtcNow();
	SaveGameObject->TotalPlayTimeSeconds = GetCurrentPlayTimeSeconds();

	const bool bCaptured = CaptureWorldState(World, SaveGameObject);
	const bool bSaved = bCaptured && UGameplayStatics::SaveGameToSlot(SaveGameObject, SaveGameObject->SlotName, UserIndex);
	OnSaveFinished.Broadcast(SaveType, bSaved);

	if (!bSaved)
	{
		UE_LOG(LogNature, Warning, TEXT("Save failed for slot '%s'."), *SaveGameObject->SlotName);
	}

	return bSaved;
}

bool UNatureSaveSubsystem::LoadGameByType(UObject* WorldContextObject, ENatureSaveType SaveType, ENatureSaveReason ExpectedReasonForLog)
{
	if (!DoesSaveExist(SaveType))
	{
		OnLoadFinished.Broadcast(SaveType, false);
		return false;
	}

	UNatureRuntimeSaveGame* SaveGameObject = Cast<UNatureRuntimeSaveGame>(UGameplayStatics::LoadGameFromSlot(GetSlotNameForType(SaveType), UserIndex));
	if (!SaveGameObject)
	{
		OnLoadFinished.Broadcast(SaveType, false);
		return false;
	}

	if (SaveGameObject->SaveFormatVersion > CurrentSaveFormatVersion)
	{
		UE_LOG(LogNature, Warning, TEXT("Cannot load save '%s'. Save version %d is newer than runtime version %d."),
			*SaveGameObject->SlotName,
			SaveGameObject->SaveFormatVersion,
			CurrentSaveFormatVersion);
		OnLoadFinished.Broadcast(SaveType, false);
		return false;
	}

	const bool bLoaded = LoadSaveGameObject(WorldContextObject, SaveGameObject);
	if (!bLoaded)
	{
		UE_LOG(LogNature, Warning, TEXT("Load failed for slot '%s' with requested reason '%s'."),
			*SaveGameObject->SlotName,
			*StaticEnum<ENatureSaveReason>()->GetNameStringByValue(static_cast<int64>(ExpectedReasonForLog)));
	}

	return bLoaded;
}

bool UNatureSaveSubsystem::LoadSaveGameObject(UObject* WorldContextObject, UNatureRuntimeSaveGame* SaveGameObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World || !SaveGameObject)
	{
		OnLoadFinished.Broadcast(SaveGameObject ? SaveGameObject->SaveType : ENatureSaveType::Run, false);
		return false;
	}

	UpdatePlayTime();
	AccumulatedPlayTimeSeconds = SaveGameObject->TotalPlayTimeSeconds;
	LastPlayTimeUpdateUtc = FDateTime::UtcNow();
	CurrentCheckpointId = SaveGameObject->CurrentCheckpointId;
	PendingLoadedSave = SaveGameObject;
	RemainingRestoreAttempts = 30;

	const FString NormalizedLevelPath = NormalizeLevelPath(SaveGameObject->SavedLevel);
	if (NormalizedLevelPath.IsEmpty())
	{
		PendingLoadedSave = nullptr;
		OnLoadFinished.Broadcast(SaveGameObject->SaveType, false);
		return false;
	}

	if (GetCurrentLevelPath(World).Equals(NormalizedLevelPath, ESearchCase::CaseSensitive))
	{
		// Same-level loads can restore immediately and avoid a redundant map transition.
		TryRestorePendingLoadedSave(World);
		return true;
	}

	UGameplayStatics::OpenLevel(WorldContextObject, FName(*NormalizedLevelPath));
	return true;
}

bool UNatureSaveSubsystem::RestoreSaveGameToWorld(UWorld* World, const UNatureRuntimeSaveGame* SaveGameObject)
{
	if (!World || !SaveGameObject)
	{
		return false;
	}

	const bool bPlayerRestored = RestorePlayerState(World, SaveGameObject->PlayerData);

	TMap<FString, AActor*> SaveParticipants;
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (!IsValid(Actor) || !Actor->GetClass()->ImplementsInterface(UNatureSaveParticipantInterface::StaticClass()))
		{
			continue;
		}

		if (!NatureSave::CanActorBeSaved(Actor))
		{
			continue;
		}

		SaveParticipants.Add(NatureSave::GetActorSaveId(Actor), Actor);
	}

	for (const FNatureSavedActorData& SavedActor : SaveGameObject->SavedActors)
	{
		AActor** FoundActorPtr = SaveParticipants.Find(SavedActor.SaveId);
		if (!FoundActorPtr || !IsValid(*FoundActorPtr))
		{
			UE_LOG(LogNature, Verbose, TEXT("Save participant '%s' was not found during restore."), *SavedActor.SaveId);
			continue;
		}

		AActor* Actor = *FoundActorPtr;
		FMemoryReader MemoryReader(SavedActor.ByteData);
		NatureSave::FSaveGameArchive SaveArchive(MemoryReader);
		Actor->Serialize(SaveArchive);

		if (SavedActor.bShouldRestoreTransform)
		{
			Actor->SetActorTransform(SavedActor.ActorTransform, false, nullptr, ETeleportType::TeleportPhysics);
		}

		Actor->SetActorHiddenInGame(SavedActor.bHiddenInGame);
		INatureSaveParticipantInterface::Execute_OnNaturePostLoad(Actor);
	}

	return bPlayerRestored || !SaveGameObject->PlayerData.bHasPlayerTransform;
}

bool UNatureSaveSubsystem::CaptureWorldState(UWorld* World, UNatureRuntimeSaveGame* SaveGameObject)
{
	if (!World || !SaveGameObject)
	{
		return false;
	}

	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0))
	{
		if (APawn* PlayerPawn = PlayerController->GetPawn())
		{
			SaveGameObject->PlayerData.bHasPlayerTransform = true;
			SaveGameObject->PlayerData.PlayerTransform = PlayerPawn->GetActorTransform();
			SaveGameObject->PlayerData.ControlRotation = PlayerController->GetControlRotation();
		}
	}

	SaveGameObject->SavedActors.Reset();

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Actor = *It;
		if (!IsValid(Actor) || !Actor->GetClass()->ImplementsInterface(UNatureSaveParticipantInterface::StaticClass()))
		{
			continue;
		}

		if (!NatureSave::CanActorBeSaved(Actor))
		{
			continue;
		}

		INatureSaveParticipantInterface::Execute_OnNaturePreSave(Actor);

		FNatureSavedActorData& SavedActor = SaveGameObject->SavedActors.AddDefaulted_GetRef();
		SavedActor.SaveId = NatureSave::GetActorSaveId(Actor);
		SavedActor.ActorClass = FSoftClassPath(Actor->GetClass());
		SavedActor.bShouldRestoreTransform = INatureSaveParticipantInterface::Execute_ShouldSaveTransform(Actor);
		SavedActor.bHiddenInGame = Actor->IsHidden();
		if (SavedActor.bShouldRestoreTransform)
		{
			SavedActor.ActorTransform = Actor->GetActorTransform();
		}

		FMemoryWriter MemoryWriter(SavedActor.ByteData);
		NatureSave::FSaveGameArchive SaveArchive(MemoryWriter);
		Actor->Serialize(SaveArchive);
	}

	return true;
}

bool UNatureSaveSubsystem::RestorePlayerState(UWorld* World, const FNaturePlayerSaveData& PlayerData) const
{
	if (!World || !PlayerData.bHasPlayerTransform)
	{
		return true;
	}

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0);
	APawn* PlayerPawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	if (!PlayerPawn)
	{
		return false;
	}

	PlayerPawn->SetActorTransform(PlayerData.PlayerTransform, false, nullptr, ETeleportType::TeleportPhysics);
	PlayerController->SetControlRotation(PlayerData.ControlRotation);
	return true;
}

bool UNatureSaveSubsystem::TryGetContinueSaveType(ENatureSaveType& OutSaveType) const
{
	const FNatureSaveSlotInfo RunSlotInfo = GetSaveSlotInfo(ENatureSaveType::Run);
	const FNatureSaveSlotInfo AutoSlotInfo = GetSaveSlotInfo(ENatureSaveType::Auto);

	if (!RunSlotInfo.bExists && !AutoSlotInfo.bExists)
	{
		return false;
	}

	if (RunSlotInfo.bExists && !AutoSlotInfo.bExists)
	{
		OutSaveType = ENatureSaveType::Run;
		return true;
	}

	if (!RunSlotInfo.bExists && AutoSlotInfo.bExists)
	{
		OutSaveType = ENatureSaveType::Auto;
		return true;
	}

	// Continue should resume the newest playable state, whether it came from manual save or autosave.
	OutSaveType = AutoSlotInfo.SavedAtUtc > RunSlotInfo.SavedAtUtc
		? ENatureSaveType::Auto
		: ENatureSaveType::Run;
	return true;
}

void UNatureSaveSubsystem::HandlePostLoadMap(UWorld* LoadedWorld)
{
	if (!PendingLoadedSave || !LoadedWorld)
	{
		return;
	}

	LastPlayTimeUpdateUtc = FDateTime::UtcNow();
	TryRestorePendingLoadedSave(LoadedWorld);
}

void UNatureSaveSubsystem::TryRestorePendingLoadedSave(UWorld* LoadedWorld)
{
	if (!PendingLoadedSave || !LoadedWorld)
	{
		return;
	}

	const bool bNeedsPlayer = PendingLoadedSave->PlayerData.bHasPlayerTransform;
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(LoadedWorld, 0);
	APawn* PlayerPawn = PlayerController ? PlayerController->GetPawn() : nullptr;
	if (bNeedsPlayer && !PlayerPawn)
	{
		if (RemainingRestoreAttempts-- > 0)
		{
			// Possession may happen a few ticks after map load, so retry before failing the restore.
			FTimerDelegate RetryDelegate;
			RetryDelegate.BindUObject(this, &ThisClass::TryRestorePendingLoadedSave, LoadedWorld);
			LoadedWorld->GetTimerManager().SetTimerForNextTick(RetryDelegate);
		}
		else
		{
			UE_LOG(LogNature, Warning, TEXT("Timed out waiting for player pawn while restoring save '%s'."), *PendingLoadedSave->SlotName);
			OnLoadFinished.Broadcast(PendingLoadedSave->SaveType, false);
			PendingLoadedSave = nullptr;
		}
		return;
	}

	const ENatureSaveType LoadedSaveType = PendingLoadedSave->SaveType;
	const bool bRestored = RestoreSaveGameToWorld(LoadedWorld, PendingLoadedSave);
	OnLoadFinished.Broadcast(LoadedSaveType, bRestored);
	PendingLoadedSave = nullptr;
	RemainingRestoreAttempts = 0;
}

void UNatureSaveSubsystem::UpdatePlayTime()
{
	if (LastPlayTimeUpdateUtc.GetTicks() <= 0)
	{
		LastPlayTimeUpdateUtc = FDateTime::UtcNow();
		return;
	}

	const FDateTime Now = FDateTime::UtcNow();
	AccumulatedPlayTimeSeconds += (Now - LastPlayTimeUpdateUtc).GetTotalSeconds();
	LastPlayTimeUpdateUtc = Now;
}

double UNatureSaveSubsystem::GetCurrentPlayTimeSeconds()
{
	UpdatePlayTime();
	return AccumulatedPlayTimeSeconds;
}

FString UNatureSaveSubsystem::NormalizeLevelPath(const FString& LevelPath) const
{
	FString NormalizedPath = LevelPath;
	NormalizedPath.TrimStartAndEndInline();

	if (NormalizedPath.IsEmpty())
	{
		return FString();
	}

	if (NormalizedPath.StartsWith(TEXT("Game/")))
	{
		NormalizedPath = FString::Printf(TEXT("/%s"), *NormalizedPath);
	}
	else if (!NormalizedPath.StartsWith(TEXT("/")))
	{
		NormalizedPath = FString::Printf(TEXT("/Game/%s"), *NormalizedPath);
	}

	if (NormalizedPath.Contains(TEXT(".")))
	{
		NormalizedPath = FPackageName::ObjectPathToPackageName(NormalizedPath);
	}

	return NormalizedPath;
}

FString UNatureSaveSubsystem::GetCurrentLevelPath(const UWorld* World) const
{
	return World ? NormalizeLevelPath(World->GetOutermost()->GetName()) : FString();
}

UWorld* UNatureSaveSubsystem::ResolveWorld(UObject* WorldContextObject) const
{
	return GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull) : nullptr;
}
