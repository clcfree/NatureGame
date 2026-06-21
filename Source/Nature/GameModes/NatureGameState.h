// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularGameState.h"
#include "NatureExperienceManagerComponent.h"
#include "NatureGameState.generated.h"

/**
 * Nature 项目的基础 GameState。
 * 持有并管理当前 Experience 的加载组件。
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base game state class used by this project."))
class NATURE_API ANatureGameState : public AModularGameStateBase
{
	GENERATED_BODY()

public:
	/** 构造 GameState 并创建 Experience 管理组件。 */
	ANatureGameState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
private:
	/** 负责加载和管理当前 gameplay Experience 的组件。 */
	UPROPERTY()
	TObjectPtr<UNatureExperienceManagerComponent> ExperienceManagerComponent;
};
