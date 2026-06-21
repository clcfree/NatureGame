// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NatureSaveTypes.generated.h"

UENUM(BlueprintType)
enum class ENatureSaveType : uint8
{
	/** 正式流程存档，通常用于继续游戏。 */
	Run UMETA(DisplayName = "Run"),
	/** 自动检查点存档。 */
	Auto UMETA(DisplayName = "Auto"),
	/** 快速存档。 */
	Quick UMETA(DisplayName = "Quick")
};

UENUM(BlueprintType)
enum class ENatureSaveReason : uint8
{
	/** 玩家手动触发保存。 */
	Manual UMETA(DisplayName = "Manual"),
	/** 到达检查点后自动保存。 */
	AutoCheckpoint UMETA(DisplayName = "Auto Checkpoint"),
	/** 快速保存。 */
	QuickSave UMETA(DisplayName = "Quick Save"),
	/** 玩家死亡后用于恢复流程的保存或读取。 */
	PlayerDeathRecovery UMETA(DisplayName = "Player Death Recovery"),
	/** 继续游戏找不到首选存档时的回退读取。 */
	ContinueFallback UMETA(DisplayName = "Continue Fallback"),
	/** 新游戏启动时建立初始运行状态。 */
	NewGameBootstrap UMETA(DisplayName = "New Game Bootstrap")
};

/** 玩家相关存档数据。 */
USTRUCT(BlueprintType)
struct FNaturePlayerSaveData
{
	GENERATED_BODY()

	/** 是否记录了玩家 Transform。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	bool bHasPlayerTransform = false;

	/** 玩家世界 Transform。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FTransform PlayerTransform = FTransform::Identity;

	/** 玩家控制器视角旋转。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FRotator ControlRotation = FRotator::ZeroRotator;
};

/** 单个参与存档 Actor 的序列化数据。 */
USTRUCT(BlueprintType)
struct FNatureSavedActorData
{
	GENERATED_BODY()

	/** 稳定存档 ID，用于加载时匹配世界中的 Actor。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FString SaveId;

	/** Actor 类型路径，用于需要动态恢复 Actor 时识别类。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FSoftClassPath ActorClass;

	/** 是否应恢复 Actor Transform。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	bool bShouldRestoreTransform = false;

	/** 保存时 Actor 是否隐藏。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	bool bHiddenInGame = false;

	/** 保存的 Actor Transform。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FTransform ActorTransform = FTransform::Identity;

	/** SaveGame 属性序列化后的原始字节数据。 */
	UPROPERTY()
	TArray<uint8> ByteData;
};

/** 存档槽元信息，用于菜单展示和选择继续游戏。 */
USTRUCT(BlueprintType)
struct FNatureSaveSlotInfo
{
	GENERATED_BODY()

	/** 该槽是否存在有效存档。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	bool bExists = false;

	/** 存档槽名称。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FString SlotName;

	/** 存档槽类型。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	ENatureSaveType SaveType = ENatureSaveType::Run;

	/** 最近一次保存原因。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	ENatureSaveReason SaveReason = ENatureSaveReason::Manual;

	/** 保存时所在关卡路径。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FString SavedLevel;

	/** 保存时所在检查点。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FName CheckpointId = NAME_None;

	/** UTC 保存时间。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FDateTime SavedAtUtc;

	/** 累计游玩时间，单位秒。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	double TotalPlayTimeSeconds = 0.0;

	/** 存档格式版本，用于后续兼容迁移。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	int32 SaveFormatVersion = 1;
};
