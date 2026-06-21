// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"
#include "NatureExperienceDefinition.generated.h"

class UGameFeatureAction;
class UNaturePawnData;
class UNatureExperienceActionSet;

/** 定义一个游戏 Experience 的配置数据。 */
UCLASS(BlueprintType, Const)
class UNatureExperienceDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** 构造一个空的 Experience 定义资源。 */
	UNatureExperienceDefinition();

	//~UObject interface
#if WITH_EDITOR
	/** 在编辑器中校验默认 Pawn、动作、动作集合和插件依赖配置是否合法。 */
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
	//~End of UObject interface

	//~UPrimaryDataAsset interface
#if WITH_EDITORONLY_DATA
	/** 更新该 Experience 引用内容对应的 Asset Bundle 数据。 */
	virtual void UpdateAssetBundleData() override;
#endif
	//~End of UPrimaryDataAsset interface

public:
	/** 该 Experience 要求启用的 Game Feature 插件列表。 */
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TArray<FString> GameFeaturesToEnable;

	/** 该 Experience 默认使用的 Pawn 数据，用于决定玩家 Pawn 类和相关配置。 */
	//@TODO: 后续考虑改为软引用。
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	TObjectPtr<const UNaturePawnData> DefaultPawnData;

	/** Experience 加载、激活、停用和卸载过程中需要执行的动作列表。 */
	UPROPERTY(EditDefaultsOnly, Instanced, Category="Actions")
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	/** 组合进该 Experience 的额外动作集合列表。 */
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	TArray<TObjectPtr<UNatureExperienceActionSet>> ActionSets;
};
