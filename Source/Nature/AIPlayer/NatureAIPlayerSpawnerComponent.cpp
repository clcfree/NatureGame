// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerSpawnerComponent.h"

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "NatureAIPlayerAIController.h"
#include "NatureAIPlayerCharacter.h"
#include "NatureAIPlayerDefinition.h"
#include "NatureAIPlayerManagerComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerSpawnerComponent)

UNatureAIPlayerSpawnerComponent::UNatureAIPlayerSpawnerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UNatureAIPlayerSpawnerComponent::SpawnAIPlayer()
{
	// 默认生成目标使用玩家 Pawn，便于行为树直接追踪玩家。
	FNatureAIPlayerSpawnContext Context;
	Context.TargetActor = GetDefaultTargetActor();
	return SpawnAIPlayerWithContext(Context);
}

bool UNatureAIPlayerSpawnerComponent::SpawnAIPlayerWithContext(const FNatureAIPlayerSpawnContext& Context)
{
	if (!CanSpawn())
	{
		return false;
	}

	FNatureAIPlayerSpawnContext SpawnContext = Context;
	if (!SpawnContext.TargetActor)
	{
		// 调用方未指定目标时，回退到组件默认目标。
		SpawnContext.TargetActor = GetDefaultTargetActor();
	}

	bool bSpawnedAny = false;
	for (int32 SpawnIndex = 0; SpawnIndex < SpawnCount; ++SpawnIndex)
	{
		// 每次循环都检查存活上限，避免一次触发生成超过组件自身限制。
		if (GetAliveSpawnedAIPlayerCount() >= MaxAliveFromThisSpawner)
		{
			break;
		}

		FTransform SpawnTransform;
		if (ResolveSpawnTransform(SpawnTransform))
		{
			// 只要本次调用成功生成过任意一个 AIPlayer，就返回 true。
			bSpawnedAny |= SpawnAIPlayerInternal(SpawnTransform, SpawnContext) != nullptr;
		}
	}

	return bSpawnedAny;
}

bool UNatureAIPlayerSpawnerComponent::CanSpawn() const
{
	const UNatureAIPlayerDefinition* Definition = GetAIPlayerDefinition();
	if (!Definition || !Definition->IsValidDefinition())
	{
		return false;
	}

	if (GetAliveSpawnedAIPlayerCount() >= MaxAliveFromThisSpawner)
	{
		return false;
	}

	if (const UNatureAIPlayerManagerComponent* Manager = UNatureAIPlayerManagerComponent::GetAIPlayerManager(this))
	{
		// 存在全局管理器时，同时遵守全局数量限制。
		return Manager->CanSpawnAIPlayer(Definition);
	}

	// 没有全局管理器时，只按本组件自身配置判断。
	return true;
}

int32 UNatureAIPlayerSpawnerComponent::GetAliveSpawnedAIPlayerCount() const
{
	int32 AliveCount = 0;
	for (const TWeakObjectPtr<ANatureAIPlayerCharacter>& AIPlayerPtr : SpawnedAIPlayers)
	{
		if (AIPlayerPtr.IsValid())
		{
			++AliveCount;
		}
	}

	return AliveCount;
}

bool UNatureAIPlayerSpawnerComponent::ResolveSpawnTransform(FTransform& OutTransform) const
{
	// 位置模式集中在这里分发，方便后续新增更多生成策略。
	switch (LocationMode)
	{
	case ENatureAIPlayerSpawnLocationMode::OwnerLocation:
		return ResolveOwnerLocation(OutTransform);
	case ENatureAIPlayerSpawnLocationMode::RandomInBox:
		return ResolveRandomInBox(OutTransform);
	default:
		return false;
	}
}

bool UNatureAIPlayerSpawnerComponent::ResolveOwnerLocation(FTransform& OutTransform) const
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return false;
	}

	OutTransform = Owner->GetActorTransform();
	return true;
}

bool UNatureAIPlayerSpawnerComponent::ResolveRandomInBox(FTransform& OutTransform) const
{
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return false;
	}

	const UBoxComponent* BoxComponent = Owner->FindComponentByClass<UBoxComponent>();
	if (!BoxComponent)
	{
		return false;
	}

	// 在 Box 的本地空间随机取点，再转换到世界坐标。
	const FVector LocalPoint = FMath::RandPointInBox(FBox(-BoxComponent->GetScaledBoxExtent(), BoxComponent->GetScaledBoxExtent()));
	const FVector CandidateLocation = BoxComponent->GetComponentTransform().TransformPosition(LocalPoint);
	FVector SpawnLocation = CandidateLocation;
	if (!ProjectToNavMesh(CandidateLocation, SpawnLocation))
	{
		return false;
	}

	OutTransform = Owner->GetActorTransform();
	OutTransform.SetLocation(SpawnLocation);
	return true;
}

bool UNatureAIPlayerSpawnerComponent::ProjectToNavMesh(const FVector& InLocation, FVector& OutLocation) const
{
	if (!bRequireNavMesh)
	{
		// 不要求 NavMesh 时，候选点本身就是最终生成位置。
		OutLocation = InLocation;
		return true;
	}

	UWorld* World = GetWorld();
	UNavigationSystemV1* NavigationSystem = World ? FNavigationSystem::GetCurrent<UNavigationSystemV1>(World) : nullptr;
	if (!NavigationSystem)
	{
		return false;
	}

	FNavLocation ProjectedLocation;
	if (NavigationSystem->ProjectPointToNavigation(InLocation, ProjectedLocation))
	{
		// 使用投射后的可导航点，避免 AI 生成在不可行走位置。
		OutLocation = ProjectedLocation.Location;
		return true;
	}

	return false;
}

ANatureAIPlayerCharacter* UNatureAIPlayerSpawnerComponent::SpawnAIPlayerInternal(const FTransform& SpawnTransform, const FNatureAIPlayerSpawnContext& Context)
{
	const UNatureAIPlayerDefinition* Definition = GetAIPlayerDefinition();
	if (!Definition || !Definition->AIPlayerCharacterClass)
	{
		return nullptr;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	ANatureAIPlayerCharacter* AIPlayer = Cast<ANatureAIPlayerCharacter>(UGameplayStatics::BeginDeferredActorSpawnFromClass(
		this,
		Definition->AIPlayerCharacterClass,
		SpawnTransform,
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn,
		GetOwner()));
	if (!AIPlayer)
	{
		return nullptr;
	}

	if (Definition->AIPlayerControllerClass)
	{
		// 允许定义资产覆盖 Character 默认的 AIControllerClass。
		AIPlayer->AIControllerClass = Definition->AIPlayerControllerClass;
	}

	UGameplayStatics::FinishSpawningActor(AIPlayer, SpawnTransform);

	// FinishSpawning 后再初始化 Movement、Controller 和 BehaviorTree。
	InitializeSpawnedAIPlayer(AIPlayer, Context);

	// 本地记录弱引用并监听销毁，便于组件自己的存活数量限制生效。
	SpawnedAIPlayers.Add(AIPlayer);
	AIPlayer->OnDestroyed.AddDynamic(this, &ThisClass::HandleSpawnedAIPlayerDestroyed);

	if (UNatureAIPlayerManagerComponent* Manager = UNatureAIPlayerManagerComponent::GetAIPlayerManager(this))
	{
		// 同步注册到全局管理器，让全局数量限制和查询接口能看到它。
		Manager->RegisterAIPlayer(AIPlayer);
	}

	return AIPlayer;
}

void UNatureAIPlayerSpawnerComponent::InitializeSpawnedAIPlayer(ANatureAIPlayerCharacter* AIPlayer, const FNatureAIPlayerSpawnContext& Context)
{
	if (!AIPlayer)
	{
		return;
	}

	if (UCharacterMovementComponent* MovementComponent = AIPlayer->GetCharacterMovement())
	{
		// 生成后按定义资产设置默认移动速度。
		const UNatureAIPlayerDefinition* Definition = GetAIPlayerDefinition();
		MovementComponent->MaxWalkSpeed = Definition ? Definition->WalkSpeed : MovementComponent->MaxWalkSpeed;
	}

	if (!AIPlayer->GetController())
	{
		// 确保运行时 Spawn 的角色拥有 AIController。
		AIPlayer->SpawnDefaultController();
	}

	if (ANatureAIPlayerAIController* AIPlayerController = Cast<ANatureAIPlayerAIController>(AIPlayer->GetController()))
	{
		// 将目标 Actor 和行为配置交给专用 AIController 初始化。
		AIPlayerController->InitializeAIPlayerAI(AIPlayer, GetAIPlayerDefinition(), Context.TargetActor);
	}
}

AActor* UNatureAIPlayerSpawnerComponent::GetDefaultTargetActor() const
{
	return UGameplayStatics::GetPlayerPawn(this, 0);
}

const UNatureAIPlayerDefinition* UNatureAIPlayerSpawnerComponent::GetAIPlayerDefinition() const
{
	return AIPlayerDefinition ? AIPlayerDefinition->GetDefaultObject<UNatureAIPlayerDefinition>() : nullptr;
}

void UNatureAIPlayerSpawnerComponent::HandleSpawnedAIPlayerDestroyed(AActor* DestroyedActor)
{
	ANatureAIPlayerCharacter* DestroyedAIPlayer = Cast<ANatureAIPlayerCharacter>(DestroyedActor);

	// 移除已销毁对象，同时顺手清理历史失效弱引用。
	SpawnedAIPlayers.RemoveAll([DestroyedAIPlayer](const TWeakObjectPtr<ANatureAIPlayerCharacter>& AIPlayerPtr)
	{
		return !AIPlayerPtr.IsValid() || AIPlayerPtr.Get() == DestroyedAIPlayer;
	});

	if (UNatureAIPlayerManagerComponent* Manager = UNatureAIPlayerManagerComponent::GetAIPlayerManager(this))
	{
		// 同步从全局管理器注销，避免全局计数保留旧对象。
		Manager->UnregisterAIPlayer(DestroyedAIPlayer);
	}
}
