// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "NatureSaveTypes.h"

#include "NatureRuntimeSaveGame.generated.h"

/** 运行时存档对象，保存关卡、玩家和所有参与存档 Actor 的数据。 */
UCLASS(BlueprintType)
class NATURE_API UNatureRuntimeSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	/** 当前存档槽名称。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FString SlotName;

	/** 当前存档槽类型。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	ENatureSaveType SaveType = ENatureSaveType::Run;

	/** 本次保存原因。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	ENatureSaveReason SaveReason = ENatureSaveReason::Manual;

	/** 存档格式版本。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	int32 SaveFormatVersion = 1;

	/** 保存时所在关卡路径。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FString SavedLevel;

	/** 保存时所在检查点。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FName CurrentCheckpointId = NAME_None;

	/** UTC 保存时间。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FDateTime SavedAtUtc;

	/** 累计游玩时间，单位秒。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	double TotalPlayTimeSeconds = 0.0;

	/** 玩家 Transform 和视角数据。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	FNaturePlayerSaveData PlayerData;

	/** 世界中参与存档 Actor 的数据列表。 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Save")
	TArray<FNatureSavedActorData> SavedActors;
};
