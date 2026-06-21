// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerSpawnerActor.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Nature/GameModes/NatureExperienceManagerComponent.h"
#include "NatureAIPlayerSpawnerComponent.h"
#include "TimerManager.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerSpawnerActor)

ANatureAIPlayerSpawnerActor::ANatureAIPlayerSpawnerActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// 生成器本身只响应 Experience 加载和手动触发，不需要 Tick。
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	// Box 只作为随机生成范围使用，不参与碰撞。
	SpawnBox = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBox"));
	SpawnBox->SetupAttachment(SceneRoot);
	SpawnBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnBox->SetHiddenInGame(true);
	SpawnBox->SetBoxExtent(FVector(500.0f));

	AIPlayerSpawnerComponent = CreateDefaultSubobject<UNatureAIPlayerSpawnerComponent>(TEXT("AIPlayerSpawnerComponent"));
}

void ANatureAIPlayerSpawnerActor::BeginPlay()
{
	Super::BeginPlay();

	// 等 Experience 加载完成后再生成，保证 GameState 和相关管理组件已初始化。
	if (UWorld* World = GetWorld())
	{
		if (AGameStateBase* GameState = World->GetGameState())
		{
			if (UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>())
			{
				ExperienceComponent->CallOrRegister_OnExperienceLoaded(
					FOnNatureExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
			}
		}
	}
}

void ANatureAIPlayerSpawnerActor::TriggerSpawn()
{
	if (AIPlayerSpawnerComponent)
	{
		// 具体生成规则由组件配置决定。
		AIPlayerSpawnerComponent->SpawnAIPlayer();
	}
}

void ANatureAIPlayerSpawnerActor::OnExperienceLoaded(const UNatureExperienceDefinition* /*CurrentExperience*/)
{
	if (UWorld* World = GetWorld())
	{
		// 延迟到下一帧生成，避免加载完成回调内其他系统仍在初始化。
		World->GetTimerManager().SetTimerForNextTick(this, &ThisClass::TriggerSpawn);
	}
}
