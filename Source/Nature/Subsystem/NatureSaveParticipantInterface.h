// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "NatureSaveParticipantInterface.generated.h"

/** 标记对象可参与 Nature 存档系统。 */
UINTERFACE(BlueprintType)
class NATURE_API UNatureSaveParticipantInterface : public UInterface
{
	GENERATED_BODY()
};

/** 存档参与者接口；实现后 SaveSubsystem 会采集和恢复该对象的 SaveGame 属性。 */
class NATURE_API INatureSaveParticipantInterface
{
	GENERATED_BODY()

public:
	/** 当前对象是否允许被保存。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nature|Save")
	bool CanBeSaved() const;

	/** 返回稳定存档 ID；同一关卡中必须唯一。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nature|Save")
	FString GetNatureSaveId() const;

	/** 是否保存和恢复 Actor Transform。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nature|Save")
	bool ShouldSaveTransform() const;

	/** 保存前回调，可在这里把运行时状态同步到 SaveGame 属性。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nature|Save")
	void OnNaturePreSave();

	/** 读取并反序列化后回调，可在这里刷新表现或重新绑定运行时对象。 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Nature|Save")
	void OnNaturePostLoad();
};
