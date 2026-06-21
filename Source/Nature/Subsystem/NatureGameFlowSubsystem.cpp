// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameFlowSubsystem.h"

#include "LoadingScreenManager.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/PackageName.h"
#include "NatureSaveSubsystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameFlowSubsystem)

void UNatureGameFlowSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// Flow state transitions during load depend on save callbacks being bound first.
	Collection.InitializeDependency<UNatureSaveSubsystem>();
	Super::Initialize(Collection);

	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SaveSubsystem->OnLoadFinished.AddDynamic(this, &ThisClass::HandleSaveLoadFinished);
	}

	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::HandlePostLoadMap);

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		SyncFlowStateFromWorld(GameInstance->GetWorld());
	}
}

void UNatureGameFlowSubsystem::Deinitialize()
{
	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SaveSubsystem->OnLoadFinished.RemoveAll(this);
	}

	FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);
	Super::Deinitialize();
}

bool UNatureGameFlowSubsystem::StartNewGame(UObject* WorldContextObject, const FString& LevelPath)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem();
	if (!World || !SaveSubsystem)
	{
		return false;
	}

	const FString TargetLevelPath = NormalizeLevelPath(LevelPath.IsEmpty() ? DefaultNewGameMap : LevelPath);
	if (TargetLevelPath.IsEmpty())
	{
		return false;
	}

	SaveSubsystem->ResetRuntimeState(true, true);
	SaveSubsystem->BeginNewRun();
	SetFlowState(ENatureGameFlowState::StartingNewGame);
	UGameplayStatics::SetGamePaused(World, false);
	PrepareWorldForGameplay(WorldContextObject);
	UGameplayStatics::OpenLevel(WorldContextObject, FName(*TargetLevelPath));
	return true;
}

bool UNatureGameFlowSubsystem::ContinueGame(UObject* WorldContextObject)
{
	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SetFlowState(ENatureGameFlowState::LoadingSave);
		if (SaveSubsystem->ContinueGame(WorldContextObject))
		{
			PrepareWorldForGameplay(WorldContextObject);
			return true;
		}
	}

	SetFlowState(ENatureGameFlowState::MainMenu);
	return false;
}

bool UNatureGameFlowSubsystem::LoadRunGame(UObject* WorldContextObject)
{
	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SetFlowState(ENatureGameFlowState::LoadingSave);
		if (SaveSubsystem->LoadRunGame(WorldContextObject))
		{
			PrepareWorldForGameplay(WorldContextObject);
			return true;
		}
	}

	SetFlowState(ENatureGameFlowState::MainMenu);
	return false;
}

bool UNatureGameFlowSubsystem::LoadAutoGame(UObject* WorldContextObject)
{
	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SetFlowState(ENatureGameFlowState::LoadingSave);
		if (SaveSubsystem->LoadAutoGame(WorldContextObject))
		{
			PrepareWorldForGameplay(WorldContextObject);
			return true;
		}
	}

	SetFlowState(ENatureGameFlowState::MainMenu);
	return false;
}

bool UNatureGameFlowSubsystem::QuickLoad(UObject* WorldContextObject)
{
	if (UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem())
	{
		SetFlowState(ENatureGameFlowState::LoadingSave);
		if (SaveSubsystem->QuickLoad(WorldContextObject))
		{
			PrepareWorldForGameplay(WorldContextObject);
			return true;
		}
	}

	SetFlowState(ENatureGameFlowState::MainMenu);
	return false;
}

bool UNatureGameFlowSubsystem::PauseGame(UObject* WorldContextObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World || CurrentFlowState != ENatureGameFlowState::Playing)
	{
		return false;
	}

	if (!UGameplayStatics::SetGamePaused(World, true))
	{
		return false;
	}

	SetFlowState(ENatureGameFlowState::Paused);
	return true;
}

bool UNatureGameFlowSubsystem::ResumeGame(UObject* WorldContextObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	// if (!World || CurrentFlowState != ENatureGameFlowState::Paused)
	// {
	// 	return false;
	// }

	if (!UGameplayStatics::SetGamePaused(World, false))
	{
		return false;
	}

	SetFlowState(ENatureGameFlowState::Playing);
	return true;
}

bool UNatureGameFlowSubsystem::TogglePause(UObject* WorldContextObject)
{
	if (CurrentFlowState == ENatureGameFlowState::Paused)
	{
		return ResumeGame(WorldContextObject);
	}

	if (CurrentFlowState == ENatureGameFlowState::Playing)
	{
		return PauseGame(WorldContextObject);
	}

	return false;
}

bool UNatureGameFlowSubsystem::ReturnToMainMenu(UObject* WorldContextObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	const FString TargetLevelPath = NormalizeLevelPath(MainMenuMap);
	if (!World || TargetLevelPath.IsEmpty())
	{
		return false;
	}

	UGameplayStatics::SetGamePaused(World, false);
	SetFlowState(ENatureGameFlowState::ReturningToMainMenu);
	UGameplayStatics::OpenLevel(WorldContextObject, FName(*TargetLevelPath));
	return true;
}

bool UNatureGameFlowSubsystem::EndGame(UObject* WorldContextObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World)
	{
		return false;
	}

	UGameplayStatics::SetGamePaused(World, false);
	UKismetSystemLibrary::QuitGame(
		WorldContextObject,
		UGameplayStatics::GetPlayerController(World, 0),
		EQuitPreference::Quit,
		false);
	return true;
}

bool UNatureGameFlowSubsystem::HandlePlayerDeath(UObject* WorldContextObject)
{
	if (!EnterGameOverState(WorldContextObject))
	{
		return false;
	}
	
	return true;
	// return LoadAutoGame(WorldContextObject);
}

bool UNatureGameFlowSubsystem::NotifyCheckpointReached(UObject* WorldContextObject, FName CheckpointId, bool bTriggerAutoSave)
{
	UNatureSaveSubsystem* SaveSubsystem = GetSaveSubsystem();
	if (!SaveSubsystem || CheckpointId.IsNone())
	{
		return false;
	}

	SaveSubsystem->SetCurrentCheckpointId(CheckpointId);
	if (!bTriggerAutoSave)
	{
		return true;
	}

	return SaveSubsystem->SaveAutoGame(WorldContextObject, ENatureSaveReason::AutoCheckpoint);
}

ENatureGameFlowState UNatureGameFlowSubsystem::GetFlowState() const
{
	return CurrentFlowState;
}

bool UNatureGameFlowSubsystem::IsBusy() const
{
	return CurrentFlowState == ENatureGameFlowState::StartingNewGame
		|| CurrentFlowState == ENatureGameFlowState::LoadingSave
		|| CurrentFlowState == ENatureGameFlowState::ReturningToMainMenu;
}

void UNatureGameFlowSubsystem::HandleSaveLoadFinished(ENatureSaveType SaveType, bool bSuccess)
{
	if (!bSuccess)
	{
		if (CurrentFlowState == ENatureGameFlowState::LoadingSave)
		{
			SetFlowState(ENatureGameFlowState::MainMenu);
		}
		return;
	}

	if (CurrentFlowState == ENatureGameFlowState::LoadingSave)
	{
		SetFlowState(ENatureGameFlowState::Playing);
	}
}

void UNatureGameFlowSubsystem::HandlePostLoadMap(UWorld* LoadedWorld)
{
	if (!LoadedWorld)
	{
		return;
	}

	SyncFlowStateFromWorld(LoadedWorld);
}

bool UNatureGameFlowSubsystem::EnterGameOverState(UObject* WorldContextObject)
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World)
	{
		return false;
	}

	UGameplayStatics::SetGamePaused(World, false);
	SetFlowState(ENatureGameFlowState::GameOver);
	return true;
}

void UNatureGameFlowSubsystem::SyncFlowStateFromWorld(UWorld* World)
{
	if (!World)
	{
		return;
	}

	const FString CurrentLevelPath = NormalizeLevelPath(World->GetOutermost()->GetName());
	if (CurrentLevelPath.Equals(NormalizeLevelPath(MainMenuMap), ESearchCase::CaseSensitive))
	{
		SetFlowState(ENatureGameFlowState::MainMenu);
		return;
	}

	if (CurrentFlowState == ENatureGameFlowState::StartingNewGame)
	{
		UGameplayStatics::SetGamePaused(World, false);
		RestoreGameplayInput(World);
		SetFlowState(ENatureGameFlowState::Playing);
		return;
	}

	if (CurrentFlowState == ENatureGameFlowState::LoadingSave)
	{
		UGameplayStatics::SetGamePaused(World, false);
		RestoreGameplayInput(World);
		SetFlowState(ENatureGameFlowState::Playing);
		return;
	}

	if (CurrentFlowState == ENatureGameFlowState::Booting
		|| CurrentFlowState == ENatureGameFlowState::ReturningToMainMenu)
	{
		// Reaching a non-menu map without an explicit transition means gameplay is already active.
		UGameplayStatics::SetGamePaused(World, false);
		RestoreGameplayInput(World);
		SetFlowState(ENatureGameFlowState::Playing);
	}
}

void UNatureGameFlowSubsystem::PrepareWorldForGameplay(UObject* WorldContextObject) const
{
	UWorld* World = ResolveWorld(WorldContextObject);
	if (!World)
	{
		return;
	}

	// Flow changes can leave menu widgets behind; clear them before handing control back to gameplay.
	UWidgetLayoutLibrary::RemoveAllWidgets(WorldContextObject);
	RestoreGameplayInput(World);
}

void UNatureGameFlowSubsystem::RestoreGameplayInput(UWorld* World) const
{
	if (!World)
	{
		return;
	}

	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0))
	{
		FInputModeGameOnly InputMode;
		InputMode.SetConsumeCaptureMouseDown(false);
		PlayerController->SetInputMode(InputMode);
		PlayerController->SetShowMouseCursor(false);
		PlayerController->FlushPressedKeys();
	}
}

void UNatureGameFlowSubsystem::SetFlowState(ENatureGameFlowState NewState)
{
	if (CurrentFlowState == NewState)
	{
		return;
	}

	const ENatureGameFlowState PreviousState = CurrentFlowState;
	CurrentFlowState = NewState;
	OnFlowStateChanged.Broadcast(PreviousState, NewState);
}

UWorld* UNatureGameFlowSubsystem::ResolveWorld(UObject* WorldContextObject) const
{
	return GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull) : nullptr;
}

UNatureSaveSubsystem* UNatureGameFlowSubsystem::GetSaveSubsystem() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UNatureSaveSubsystem>() : nullptr;
}

FString UNatureGameFlowSubsystem::NormalizeLevelPath(const FString& LevelPath) const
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
