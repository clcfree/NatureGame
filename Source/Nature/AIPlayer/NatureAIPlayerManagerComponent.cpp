// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerManagerComponent.h"

#include "EngineUtils.h"
#include "GameFramework/Actor.h"
#include "GameFramework/GameStateBase.h"
#include "NatureAIPlayerCharacter.h"
#include "NatureAIPlayerDefinition.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerManagerComponent)

UNatureAIPlayerManagerComponent::UNatureAIPlayerManagerComponent()
{
	// 管理器只响应注册、注销和查询，不需要每帧更新。
	PrimaryComponentTick.bCanEverTick = false;
}

void UNatureAIPlayerManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 关卡结束或组件销毁时清空运行时弱引用。
	AliveAIPlayers.Reset();

	Super::EndPlay(EndPlayReason);
}

UNatureAIPlayerManagerComponent* UNatureAIPlayerManagerComponent::GetAIPlayerManager(const UObject* WorldContextObject)
{
	const UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
	if (!World)
	{
		return nullptr;
	}

	// 推荐挂在 GameState 上，先查 GameState 可以避免全场景遍历。
	if (AGameStateBase* GameState = World->GetGameState())
	{
		if (UNatureAIPlayerManagerComponent* Manager = GameState->FindComponentByClass<UNatureAIPlayerManagerComponent>())
		{
			return Manager;
		}
	}

	// 兜底允许把管理器挂在普通 Actor 上。
	for (TActorIterator<AActor> It(World); It; ++It)
	{
		if (UNatureAIPlayerManagerComponent* Manager = It->FindComponentByClass<UNatureAIPlayerManagerComponent>())
		{
			return Manager;
		}
	}

	return nullptr;
}

bool UNatureAIPlayerManagerComponent::CanSpawnAIPlayer(const UNatureAIPlayerDefinition* AIPlayerDefinition) const
{
	return AIPlayerDefinition && AIPlayerDefinition->IsValidDefinition() && GetAliveAIPlayerCount() < MaxGlobalAliveAIPlayers;
}

void UNatureAIPlayerManagerComponent::RegisterAIPlayer(ANatureAIPlayerCharacter* AIPlayer)
{
	if (!IsValid(AIPlayer))
	{
		return;
	}

	// 注册前顺手清理失效项，避免数量判断被旧弱引用影响。
	ClearInvalidAIPlayers();

	// 防止同一个 AIPlayer 被重复注册。
	if (!AliveAIPlayers.ContainsByPredicate([AIPlayer](const TWeakObjectPtr<ANatureAIPlayerCharacter>& ExistingAIPlayer)
	{
		return ExistingAIPlayer.Get() == AIPlayer;
	}))
	{
		AliveAIPlayers.Add(AIPlayer);
		// 监听销毁，保证外部 Destroy Actor 时也能自动从管理器注销。
		AIPlayer->OnDestroyed.AddDynamic(this, &ThisClass::HandleAIPlayerDestroyed);
	}
}

void UNatureAIPlayerManagerComponent::UnregisterAIPlayer(ANatureAIPlayerCharacter* AIPlayer)
{
	// 移除目标 AIPlayer，同时清理已经失效的弱引用。
	AliveAIPlayers.RemoveAll([AIPlayer](const TWeakObjectPtr<ANatureAIPlayerCharacter>& ExistingAIPlayer)
	{
		return !ExistingAIPlayer.IsValid() || ExistingAIPlayer.Get() == AIPlayer;
	});

	if (AIPlayer)
	{
		// 避免重复注销或组件销毁后继续收到回调。
		AIPlayer->OnDestroyed.RemoveDynamic(this, &ThisClass::HandleAIPlayerDestroyed);
	}
}

int32 UNatureAIPlayerManagerComponent::GetAliveAIPlayerCount() const
{
	int32 AliveCount = 0;
	for (const TWeakObjectPtr<ANatureAIPlayerCharacter>& AIPlayerPtr : AliveAIPlayers)
	{
		if (AIPlayerPtr.IsValid())
		{
			++AliveCount;
		}
	}

	return AliveCount;
}

TArray<ANatureAIPlayerCharacter*> UNatureAIPlayerManagerComponent::GetAliveAIPlayers() const
{
	TArray<ANatureAIPlayerCharacter*> Result;
	for (const TWeakObjectPtr<ANatureAIPlayerCharacter>& AIPlayerPtr : AliveAIPlayers)
	{
		if (ANatureAIPlayerCharacter* AIPlayer = AIPlayerPtr.Get())
		{
			Result.Add(AIPlayer);
		}
	}

	return Result;
}

void UNatureAIPlayerManagerComponent::ClearInvalidAIPlayers()
{
	AliveAIPlayers.RemoveAll([](const TWeakObjectPtr<ANatureAIPlayerCharacter>& AIPlayerPtr)
	{
		return !AIPlayerPtr.IsValid();
	});
}

void UNatureAIPlayerManagerComponent::HandleAIPlayerDestroyed(AActor* DestroyedActor)
{
	UnregisterAIPlayer(Cast<ANatureAIPlayerCharacter>(DestroyedActor));
}
