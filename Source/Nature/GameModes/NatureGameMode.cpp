// Fill out your copyright notice in the Description page of Project Settings.
#include "NatureGameMode.h"

#include "NatureExperienceManagerComponent.h"
#include "NatureGameState.h"
#include "NatureWorldSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Nature/NatureLogChannels.h"
#include "Nature/Charactor/NaturePawn.h"
#include "Nature/Player/NaturePlayerController.h"
#include "Nature/Player/NaturePlayerState.h"
#include "Nature/UI/NatureHUD.h"
#include "Nature/Charactor/NaturePawnData.h"
#include "Nature/Charactor/NaturePawnExtensionComponent.h"
#include "Nature/System/NatureAssetManager.h"


ANatureGameMode::ANatureGameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 设置默认类
	PlayerControllerClass = ANaturePlayerController::StaticClass();
	PlayerStateClass = ANaturePlayerState::StaticClass();
	GameStateClass = ANatureGameState::StaticClass();
	HUDClass = ANatureHUD::StaticClass();
	DefaultPawnClass = ANaturePawn::StaticClass();
}

void ANatureGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	// 等到下一帧再分配 Experience，给启动配置初始化留出时间。
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::OnMatchAssignmentGiven);
}

void ANatureGameMode::OnMatchAssignmentGiven()
{
	UWorld* World = GetWorld();
	FPrimaryAssetId ExperienceId;
	
	if (!ExperienceId.IsValid() && UGameplayStatics::HasOption(OptionsString, TEXT("Experience")))
	{
		const FString ExperienceFromOptions = UGameplayStatics::ParseOption(OptionsString, TEXT("Experience"));
		ExperienceId = FPrimaryAssetId(FPrimaryAssetType(UNatureExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromOptions));
	}
	// 检查命令行是否指定了 Experience。
	if (!ExperienceId.IsValid())
	{
		FString ExperienceFromCommandLine;
		if (FParse::Value(FCommandLine::Get(), TEXT("Experience="), ExperienceFromCommandLine))
		{
			ExperienceId = FPrimaryAssetId::ParseTypeAndName(ExperienceFromCommandLine);
			if (!ExperienceId.PrimaryAssetType.IsValid())
			{
				ExperienceId = FPrimaryAssetId(FPrimaryAssetType(UNatureExperienceDefinition::StaticClass()->GetFName()), FName(*ExperienceFromCommandLine));
			}
		}
	}
	// 检查 WorldSettings 是否配置了默认 Experience。
	if (!ExperienceId.IsValid())
	{
		if (ANatureWorldSettings* TypedWorldSettings = Cast<ANatureWorldSettings>(GetWorldSettings()))
		{
			ExperienceId = TypedWorldSettings->GetDefaultGameplayExperience();
		}
	}
	
	UNatureAssetManager& AssetManager = UNatureAssetManager::Get();
	if (ExperienceId.IsValid())
	{
		UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>();
		check(ExperienceComponent);
		
		// 通过资产管理器解析 Experience 资源路径。
		FSoftObjectPath AssetPath = AssetManager.GetPrimaryAssetPath(ExperienceId);
		TSubclassOf<UNatureExperienceDefinition> AssetClass = Cast<UClass>(AssetPath.TryLoad());
		check(AssetClass);
		const UNatureExperienceDefinition* Experience = GetDefault<UNatureExperienceDefinition>(AssetClass);

		check(Experience != nullptr);
		ExperienceComponent->SetCurrentExperience(Experience);
	}
}

UClass* ANatureGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (const UNaturePawnData* PawnData =  GetPawnDataForController(InController))
	{
		if (PawnData->PawnClass)
		{
			return PawnData->PawnClass;
		}
	}

	return Super::GetDefaultPawnClassForController_Implementation(InController);
}

APawn* ANatureGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Instigator = GetInstigator();
	SpawnInfo.ObjectFlags |= RF_Transient;	// 不把默认玩家 Pawn 保存进地图。
	SpawnInfo.bDeferConstruction = true;

	if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
	{
		if (APawn* SpawnedPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo))
		{

			if (UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(SpawnedPawn))
			{
				if (const UNaturePawnData* PawnData = GetPawnDataForController(NewPlayer))
				{
					PawnExtComp->SetPawnData(PawnData);
				}
				else
				{
					UE_LOG(LogNature, Error, TEXT("Game mode was unable to set PawnData on the spawned pawn [%s]."), *GetNameSafe(SpawnedPawn));
				}
			}
			
			SpawnedPawn->FinishSpawning(SpawnTransform);
			
			return SpawnedPawn;
		}
		else
		{
			UE_LOG(LogNature, Error, TEXT("Game mode was unable to spawn Pawn of class [%s] at [%s]."), *GetNameSafe(PawnClass), *SpawnTransform.ToHumanReadableString());
		}
	}
	else
	{
		UE_LOG(LogNature, Error, TEXT("Game mode was unable to spawn Pawn due to NULL pawn class."));
	}

	return nullptr;
}

const UNaturePawnData* ANatureGameMode::GetPawnDataForController(const AController* InController) const
{
	// 优先检查 PlayerState 上是否已经设置 PawnData。
	if (InController != nullptr)
	{
		if (const ANaturePlayerState* NaturePS = InController->GetPlayerState<ANaturePlayerState>())
		{
			if (const UNaturePawnData* PawnData = NaturePS->GetPawnData<UNaturePawnData>())
			{
				return PawnData;
			}
		}
	}

	// 如果没有，则回退到当前 Experience 的默认 PawnData。
	check(GameState);
	UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>();
	check(ExperienceComponent);

	if (ExperienceComponent->IsExperienceLoaded())
	{
		const UNatureExperienceDefinition* Experience = ExperienceComponent->GetCurrentExperienceChecked();
		if (Experience->DefaultPawnData != nullptr)
		{
			return Experience->DefaultPawnData;
		}
	}

	// Experience 尚未加载完成，此时无法取得 PawnData。
	return nullptr;
}

void ANatureGameMode::InitGameState()
{
	Super::InitGameState();

	// 监听 Experience 加载完成事件。
	UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>();
	check(ExperienceComponent);
	ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnNatureExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
}

void ANatureGameMode::OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience)
{
	// 为已经接入的玩家生成 Pawn。
	//@TODO: 这里目前只处理玩家控制器，但 GetDefaultPawnClassForController_Implementation 中跳过了所有控制器。
	// GetDefaultPawnClassForController_Implementation 可能本来也只会被玩家调用。
	for (FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
	{
		APlayerController* PC = Cast<APlayerController>(*Iterator);
		if ((PC != nullptr) && (PC->GetPawn() == nullptr))
		{
			if (PlayerCanRestart(PC))
			{
				RestartPlayer(PC);
			}
		}
	}	
}

void ANatureGameMode::GenericPlayerInitialization(AController* NewPlayer)
{
	Super::GenericPlayerInitialization(NewPlayer);

	OnGameModePlayerInitialized.Broadcast(this, NewPlayer);
}

void ANatureGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	// 延迟启动新玩家，直到 Experience 加载完成。
	// 在此之前登录的玩家会由 OnExperienceLoaded 启动。
	if (IsExperienceLoaded())
	{
		Super::HandleStartingNewPlayer_Implementation(NewPlayer);
	}
}

bool ANatureGameMode::IsExperienceLoaded() const
{
	check(GameState);
	UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>();
	check(ExperienceComponent);

	return ExperienceComponent->IsExperienceLoaded();
}

bool ANatureGameMode::UpdatePlayerStartSpot(AController* Player, const FString& Portal, FString& OutErrorMessage)
{
	// 此处不做处理，等到 PostLogin 后再真正尝试生成玩家。
	// 现在处理过早，队伍分配等系统可能还没有完成。
	return true;
}

bool ANatureGameMode::PlayerCanRestart_Implementation(APlayerController* Player)
{
	return ControllerCanRestart(Player);
}

bool ANatureGameMode::ControllerCanRestart(AController* Controller)
{
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{	
		if (!Super::PlayerCanRestart_Implementation(PC))
		{
			return false;
		}
	}
	else
	{
		// AI 控制器版本的 Super::PlayerCanRestart_Implementation 判断。
		if ((Controller == nullptr) || Controller->IsPendingKillPending())
		{
			return false;
		}
	}

	return true;
}

void ANatureGameMode::FailedToRestartPlayer(AController* NewPlayer)
{
	Super::FailedToRestartPlayer(NewPlayer);

	// 如果生成 Pawn 失败，则在确认仍有 Pawn 类可用后再尝试重试。
	// 避免在没有 Pawn 类时无限重试。
	if (UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer))
	{
		if (APlayerController* NewPC = Cast<APlayerController>(NewPlayer))
		{
			// 玩家控制器不要无限循环重试；如果已经不允许重生，则停止尝试。
			if (PlayerCanRestart(NewPC))
			{
				RequestPlayerRestartNextFrame(NewPlayer, false);			
			}
			else
			{
				UE_LOG(LogNature, Verbose, TEXT("FailedToRestartPlayer(%s) and PlayerCanRestart returned false, so we're not going to try again."), *GetPathNameSafe(NewPlayer));
			}
		}
		else
		{
			RequestPlayerRestartNextFrame(NewPlayer, false);
		}
	}
	else
	{
		UE_LOG(LogNature, Verbose, TEXT("FailedToRestartPlayer(%s) but there's no pawn class so giving up."), *GetPathNameSafe(NewPlayer));
	}
}

void ANatureGameMode::RequestPlayerRestartNextFrame(AController* Controller, bool bForceReset)
{
	if (bForceReset && (Controller != nullptr))
	{
		Controller->Reset();
	}

	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		GetWorldTimerManager().SetTimerForNextTick(PC, &APlayerController::ServerRestartPlayer_Implementation);
	}
}
