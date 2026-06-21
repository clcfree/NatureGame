// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"
#include "NatureExperienceActionSet.generated.h"

class UGameFeatureAction;

/** 定义进入某个 Experience 时需要执行的一组动作。 */
UCLASS(BlueprintType, NotBlueprintable)
class UNatureExperienceActionSet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** 构造一个空的 Experience 动作集合资源。 */
	UNatureExperienceActionSet();

	//~UObject interface
#if WITH_EDITOR
	/** 在编辑器中校验动作和 Game Feature 依赖配置是否合法。 */
	virtual EDataValidationResult IsDataValid(class FDataValidationContext& Context) const override;
#endif
	//~End of UObject interface

	//~UPrimaryDataAsset interface
#if WITH_EDITORONLY_DATA
	/** 更新该资源引用内容对应的 Asset Bundle 数据。 */
	virtual void UpdateAssetBundleData() override;
#endif
	//~End of UPrimaryDataAsset interface

public:
	/** Experience 加载、激活、停用和卸载过程中需要执行的动作列表。 */
	UPROPERTY(EditAnywhere, Instanced, Category="Actions to Perform")
	TArray<TObjectPtr<UGameFeatureAction>> Actions;

	/** 该动作集合要求启用的 Game Feature 插件列表。 */
	UPROPERTY(EditAnywhere, Category="Feature Dependencies")
	TArray<FString> GameFeaturesToEnable;
};
