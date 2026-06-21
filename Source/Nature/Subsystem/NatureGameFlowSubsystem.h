// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "LoadingProcessInterface.h"
#include "NatureSaveTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "NatureGameFlowSubsystem.generated.h"

class UNatureSaveSubsystem;

UENUM(BlueprintType)
enum class ENatureGameFlowState : uint8
{
	/** 游戏实例刚启动，还未进入稳定界面。 */
	Booting UMETA(DisplayName = "Booting"),
	/** 主菜单状态。 */
	MainMenu UMETA(DisplayName = "Main Menu"),
	/** 正在启动新游戏。 */
	StartingNewGame UMETA(DisplayName = "Starting New Game"),
	/** 正在读取存档或等待地图加载。 */
	LoadingSave UMETA(DisplayName = "Loading Save"),
	/** 正常游玩状态。 */
	Playing UMETA(DisplayName = "Playing"),
	/** 暂停状态。 */
	Paused UMETA(DisplayName = "Paused"),
	/** 游戏结束状态。 */
	GameOver UMETA(DisplayName = "Game Over"),
	/** 正在返回主菜单。 */
	ReturningToMainMenu UMETA(DisplayName = "Returning To Main Menu")
};

/** 游戏流程状态变化事件。 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FNatureGameFlowStateChanged, ENatureGameFlowState, PreviousState, ENatureGameFlowState, NewState);

/** 游戏实例级流程控制器，统一处理新游戏、读档、暂停、死亡和返回菜单。 */
UCLASS(Config = Game)
class NATURE_API UNatureGameFlowSubsystem : public UGameInstanceSubsystem
	// , public ILoadingProcessInterface
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~ILoadingProcessInterface interface
	// virtual bool ShouldShowLoadingScreen(FString& OutReason) const override;

	/** 开始新游戏，可传入覆盖关卡路径。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool StartNewGame(UObject* WorldContextObject, const FString& LevelPath = TEXT(""));

	/** 从可用存档继续游戏。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool ContinueGame(UObject* WorldContextObject);

	/** 读取正式运行槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool LoadRunGame(UObject* WorldContextObject);

	/** 读取自动存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool LoadAutoGame(UObject* WorldContextObject);

	/** 读取快速存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool QuickLoad(UObject* WorldContextObject);

	/** 暂停游戏并切换流程状态。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool PauseGame(UObject* WorldContextObject);

	/** 恢复游戏并切换流程状态。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool ResumeGame(UObject* WorldContextObject);

	/** 在暂停和恢复之间切换。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool TogglePause(UObject* WorldContextObject);

	/** 返回主菜单。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool ReturnToMainMenu(UObject* WorldContextObject);

	/** 进入游戏结束状态。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool EndGame(UObject* WorldContextObject);

	/** 处理玩家死亡，通常进入 GameOver 或执行恢复流程。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool HandlePlayerDeath(UObject* WorldContextObject);

	/** 通知到达检查点，并可触发自动保存。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Flow", meta = (WorldContext = "WorldContextObject"))
	bool NotifyCheckpointReached(UObject* WorldContextObject, FName CheckpointId, bool bTriggerAutoSave = true);

	/** 当前流程状态。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Flow")
	ENatureGameFlowState GetFlowState() const;

	/** 是否处于切图、读档、新游戏等忙碌状态。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Flow")
	bool IsBusy() const;

	/** 流程状态变化时广播。 */
	UPROPERTY(BlueprintAssignable, Category = "Nature|Flow")
	FNatureGameFlowStateChanged OnFlowStateChanged;

private:
	/** 默认新游戏地图。 */
	UPROPERTY(Config, EditAnywhere, Category = "Flow")
	FString DefaultNewGameMap = TEXT("/Game/Map/Nature");

	/** 主菜单地图。 */
	UPROPERTY(Config, EditAnywhere, Category = "Flow")
	FString MainMenuMap = TEXT("/Game/Map/MainMenu");

	/** 当前流程状态。 */
	ENatureGameFlowState CurrentFlowState = ENatureGameFlowState::Booting;

	/** 监听 SaveSubsystem 的读档完成事件。 */
	UFUNCTION()
	void HandleSaveLoadFinished(ENatureSaveType SaveType, bool bSuccess);
	/** 地图加载完成后同步流程状态。 */
	void HandlePostLoadMap(UWorld* LoadedWorld);
	/** 根据当前世界判断应处于主菜单还是游玩状态。 */
	void SyncFlowStateFromWorld(UWorld* World);
	/** 进入游戏结束状态的内部实现。 */
	bool EnterGameOverState(UObject* WorldContextObject);
	/** 进入游玩前恢复世界输入和暂停状态。 */
	void PrepareWorldForGameplay(UObject* WorldContextObject) const;
	/** 恢复玩家控制器输入模式。 */
	void RestoreGameplayInput(UWorld* World) const;
	/** 设置流程状态并广播变化。 */
	void SetFlowState(ENatureGameFlowState NewState);
	/** 从 WorldContextObject 解析 UWorld。 */
	UWorld* ResolveWorld(UObject* WorldContextObject) const;
	/** 获取 SaveSubsystem。 */
	UNatureSaveSubsystem* GetSaveSubsystem() const;
	/** 规范化关卡路径。 */
	FString NormalizeLevelPath(const FString& LevelPath) const;
};
