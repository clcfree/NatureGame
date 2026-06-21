// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "NatureRuntimeSaveGame.h"

#include "NatureSaveSubsystem.generated.h"

class UWorld;

/** 存档或读档完成事件，返回存档类型和是否成功。 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FNatureSaveSlotEvent, ENatureSaveType, SaveType, bool, bSuccess);

/** 游戏实例级存档系统，负责运行存档、自动存档、快速存档和世界状态恢复。 */
UCLASS(Config = Game)
class NATURE_API UNatureSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** 保存正式运行槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool SaveRunGame(UObject* WorldContextObject, ENatureSaveReason SaveReason = ENatureSaveReason::Manual);

	/** 保存自动存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool SaveAutoGame(UObject* WorldContextObject, ENatureSaveReason SaveReason = ENatureSaveReason::AutoCheckpoint);

	/** 保存快速存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool QuickSave(UObject* WorldContextObject);

	/** 读取正式运行槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool LoadRunGame(UObject* WorldContextObject);

	/** 读取自动存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool LoadAutoGame(UObject* WorldContextObject);

	/** 读取快速存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool QuickLoad(UObject* WorldContextObject);

	/** 选择最合适的存档槽继续游戏。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save", meta = (WorldContext = "WorldContextObject"))
	bool ContinueGame(UObject* WorldContextObject);

	/** 查询指定类型存档槽是否存在。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Save")
	bool DoesSaveExist(ENatureSaveType SaveType) const;

	/** 删除指定类型存档槽。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save")
	bool DeleteSave(ENatureSaveType SaveType);

	/** 重置运行时存档状态，可选删除已有槽位。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save")
	void ResetRuntimeState(bool bDeleteExistingSlots, bool bDeleteQuickSave);

	/** 开始新流程时清理运行状态并重置检查点。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save")
	void BeginNewRun();

	/** 设置当前检查点 ID。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save")
	void SetCurrentCheckpointId(FName CheckpointId);

	/** 当前检查点 ID。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Save")
	FName GetCurrentCheckpointId() const;

	/** 根据存档类型返回实际槽名。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Save")
	FString GetSlotNameForType(ENatureSaveType SaveType) const;

	/** 获取指定存档槽的元信息。 */
	UFUNCTION(BlueprintCallable, Category = "Nature|Save")
	FNatureSaveSlotInfo GetSaveSlotInfo(ENatureSaveType SaveType) const;

	/** 保存完成时广播。 */
	UPROPERTY(BlueprintAssignable, Category = "Nature|Save")
	FNatureSaveSlotEvent OnSaveFinished;

	/** 读取完成时广播。 */
	UPROPERTY(BlueprintAssignable, Category = "Nature|Save")
	FNatureSaveSlotEvent OnLoadFinished;

private:
	/** 当前存档格式版本。 */
	static constexpr int32 CurrentSaveFormatVersion = 1;

	/** 正式运行槽名。 */
	UPROPERTY(Config, EditAnywhere, Category = "Save")
	FString RunSlotName = TEXT("NatureRunSlot");

	/** 自动存档槽名。 */
	UPROPERTY(Config, EditAnywhere, Category = "Save")
	FString AutoSlotName = TEXT("NatureAutoSlot");

	/** 快速存档槽名。 */
	UPROPERTY(Config, EditAnywhere, Category = "Save")
	FString QuickSlotName = TEXT("NatureQuickSlot");

	/** SaveGame API 使用的用户索引。 */
	UPROPERTY(Config, EditAnywhere, Category = "Save", meta = (ClampMin = "0"))
	int32 UserIndex = 0;

	/** 异步切图后等待恢复到世界的存档对象。 */
	UPROPERTY(Transient)
	TObjectPtr<UNatureRuntimeSaveGame> PendingLoadedSave;

	/** 上次累计游玩时间的 UTC 时间戳。 */
	FDateTime LastPlayTimeUpdateUtc;
	/** 已累计的游玩时间，单位秒。 */
	double AccumulatedPlayTimeSeconds = 0.0;
	/** 切图后尝试恢复 PendingLoadedSave 的剩余次数。 */
	int32 RemainingRestoreAttempts = 0;
	/** 当前流程检查点 ID。 */
	FName CurrentCheckpointId = NAME_None;

	/** 按类型保存当前世界状态。 */
	bool SaveGameByType(UObject* WorldContextObject, ENatureSaveType SaveType, ENatureSaveReason SaveReason);
	/** 按类型读取存档并切换/恢复世界。 */
	bool LoadGameByType(UObject* WorldContextObject, ENatureSaveType SaveType, ENatureSaveReason ExpectedReasonForLog = ENatureSaveReason::Manual);
	/** 加载已有 SaveGame 对象。 */
	bool LoadSaveGameObject(UObject* WorldContextObject, UNatureRuntimeSaveGame* SaveGameObject);
	/** 将存档对象恢复到目标世界。 */
	bool RestoreSaveGameToWorld(UWorld* World, const UNatureRuntimeSaveGame* SaveGameObject);
	/** 采集玩家和所有存档参与者状态。 */
	bool CaptureWorldState(UWorld* World, UNatureRuntimeSaveGame* SaveGameObject);
	/** 恢复玩家位置和控制器旋转。 */
	bool RestorePlayerState(UWorld* World, const FNaturePlayerSaveData& PlayerData) const;
	/** 选择 ContinueGame 应读取的存档类型。 */
	bool TryGetContinueSaveType(ENatureSaveType& OutSaveType) const;
	/** 地图加载完成回调。 */
	void HandlePostLoadMap(UWorld* LoadedWorld);
	/** 尝试把 PendingLoadedSave 应用到刚加载的世界。 */
	void TryRestorePendingLoadedSave(UWorld* LoadedWorld);
	/** 累加游玩时间。 */
	void UpdatePlayTime();
	/** 获取当前累计游玩时间，包含本次会话尚未写入的时间。 */
	double GetCurrentPlayTimeSeconds();
	/** 规范化关卡路径，便于比较和 OpenLevel。 */
	FString NormalizeLevelPath(const FString& LevelPath) const;
	/** 获取当前世界对应的关卡路径。 */
	FString GetCurrentLevelPath(const UWorld* World) const;
	/** 从 WorldContextObject 解析 UWorld。 */
	UWorld* ResolveWorld(UObject* WorldContextObject) const;
};
