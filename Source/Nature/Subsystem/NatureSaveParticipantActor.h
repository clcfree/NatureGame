// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nature/Subsystem/NatureSaveParticipantInterface.h"

#include "NatureSaveParticipantActor.generated.h"

/** 默认存档参与者 Actor，提供开关、Transform 保存和稳定 SaveId。 */
UCLASS(Blueprintable)
class NATURE_API ANatureSaveParticipantActor : public AActor, public INatureSaveParticipantInterface
{
	GENERATED_BODY()

public:
	ANatureSaveParticipantActor();

	/** 返回最终使用的 SaveId；未填写时通常回退到 Actor 名。 */
	UFUNCTION(BlueprintPure, Category = "Nature|Save")
	FString GetResolvedNatureSaveId() const;

	virtual bool CanBeSaved_Implementation() const override;
	virtual FString GetNatureSaveId_Implementation() const override;
	virtual bool ShouldSaveTransform_Implementation() const override;
	virtual void OnNaturePreSave_Implementation() override;
	virtual void OnNaturePostLoad_Implementation() override;

protected:
	/** 是否启用该 Actor 的存档参与。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Nature|Save")
	bool bSaveParticipantEnabled = true;

	/** 是否保存和恢复 Actor Transform。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Nature|Save")
	bool bSaveActorTransform = false;

	/** 手动指定的稳定存档 ID；同一关卡中应唯一。 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Nature|Save")
	FString SaveId;
};
