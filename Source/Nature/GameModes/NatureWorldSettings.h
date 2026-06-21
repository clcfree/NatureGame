// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NatureExperienceDefinition.h"
#include "GameFramework/WorldSettings.h"
#include "NatureWorldSettings.generated.h"

class UNaturePawnData;

/** Nature 项目的 WorldSettings 扩展，用于保存关卡级 gameplay 配置。 */
UCLASS()
class ANatureWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

public:
	/** 构造 WorldSettings 并初始化默认配置。 */
	NATURE_API ANatureWorldSettings(const FObjectInitializer& ObjectInitializer);

	/** 获取服务器打开该地图时使用的默认 Experience。 */
	NATURE_API FPrimaryAssetId GetDefaultGameplayExperience() const;

public:
	/** 该地图默认使用的 gameplay Experience 资源。 */
	UPROPERTY(EditDefaultsOnly, Category=GameMode)
	TSoftClassPtr<UNatureExperienceDefinition> DefaultGameplayExperience;
};
