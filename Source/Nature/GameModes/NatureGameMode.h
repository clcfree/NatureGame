// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularGameMode.h"
#include "NatureExperienceDefinition.h"
#include "NatureExperienceManagerComponent.h"
#include "Nature/Charactor/NaturePawnData.h"
#include "NatureGameMode.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnLyraGameModePlayerInitialized, AGameModeBase* /*GameMode*/, AController* /*NewPlayer*/);
/**
 * Nature 项目的基础 GameMode。
 * 负责 Experience 分配、Pawn 生成、玩家初始化和重生流程。
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base game mode class used by this project."))
class NATURE_API ANatureGameMode: public AModularGameModeBase
{
	GENERATED_BODY()
public:
	/** 构造 Nature GameMode。 */
	ANatureGameMode(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~AGameModeBase interface
	/** 初始化地图和 Options，并启动 Experience 分配流程。 */
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	/** 根据控制器对应的 PawnData 返回默认 Pawn 类。 */
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
	/** 在指定 Transform 处为控制器生成默认 Pawn。 */
	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;
	/** 处理新玩家开始游戏时的初始化和重生。 */
	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;
	/** 判断玩家控制器当前是否允许重生。 */
	virtual bool PlayerCanRestart_Implementation(APlayerController* Player) override;
	/** 执行玩家和 AI 控制器共用的初始化逻辑。 */
	virtual void GenericPlayerInitialization(AController* NewPlayer) override;
	/** 初始化 GameState，并注册 Experience 加载完成回调。 */
	virtual void InitGameState() override;
	/** 更新控制器使用的 PlayerStart 位置。 */
	virtual bool UpdatePlayerStartSpot(AController* Player, const FString& Portal, FString& OutErrorMessage) override;
	/** 处理控制器重生失败后的重试逻辑。 */
	virtual void FailedToRestartPlayer(AController* NewPlayer) override;
	//~End of AGameModeBase interface
	
	/** 请求在下一帧重启指定控制器。 */
	UFUNCTION(BlueprintCallable)
	void RequestPlayerRestartNextFrame(AController* Controller, bool bForceReset = false);
	
	/** 获取指定控制器应该使用的 PawnData。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Pawn")
	const UNaturePawnData* GetPawnDataForController(const AController* InController) const;
	
	/** 可同时用于玩家和 AI 的重生条件判断。 */
	virtual bool ControllerCanRestart(AController* Controller);
	
	/** 控制器完成通用初始化后触发的委托。 */
	FOnLyraGameModePlayerInitialized OnGameModePlayerInitialized;
protected:	
	// UNatureExperienceDefinition* GetCurrentExperience();
	/** 处理本局比赛的 Experience 已经确定的事件。 */
	void OnMatchAssignmentGiven();
	/** 返回当前 Experience 是否已经加载完成。 */
	bool IsExperienceLoaded() const;
	/** Experience 加载完成后执行依赖 Experience 的 gameplay 初始化。 */
	void OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience);
};
