// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAIPlayerAIController.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "NatureAIPlayerDefinition.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAIPlayerAIController)

ANatureAIPlayerAIController::ANatureAIPlayerAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ANatureAIPlayerAIController::InitializeAIPlayerAI(ANatureAIPlayerCharacter* AIPlayerCharacter, const UNatureAIPlayerDefinition* AIPlayerDefinition, AActor* TargetActor)
{
	// 没有定义资产时无法知道 Blackboard 和 BehaviorTree 配置，直接跳过初始化。
	if (!AIPlayerDefinition)
	{
		return;
	}

	// 先初始化 Blackboard，后续才能安全写入目标 Actor Key。
	if (AIPlayerDefinition->BlackboardAsset)
	{
		UBlackboardComponent* BlackboardComponent = nullptr;
		UseBlackboard(AIPlayerDefinition->BlackboardAsset, BlackboardComponent);
	}

	// 允许定义资产自定义目标 Key；未配置时使用统一默认 Key。
	const FName TargetActorKeyName = AIPlayerDefinition->TargetActorBlackboardKeyName.IsNone()
		? TEXT("TargetActor")
		: AIPlayerDefinition->TargetActorBlackboardKeyName;
	SetTargetActor(TargetActor, TargetActorKeyName);

	// Blackboard 初始化和目标写入完成后再启动行为树。
	if (AIPlayerDefinition->BehaviorTree)
	{
		RunBehaviorTree(AIPlayerDefinition->BehaviorTree);
	}
}

void ANatureAIPlayerAIController::SetTargetActor(AActor* TargetActor, FName BlackboardKeyName)
{
	// 只有已成功创建 BlackboardComponent 时才能写入 Key。
	if (UBlackboardComponent* BlackboardComponent = GetBlackboardComponent())
	{
		const FName KeyName = BlackboardKeyName.IsNone() ? TEXT("TargetActor") : BlackboardKeyName;
		BlackboardComponent->SetValueAsObject(KeyName, TargetActor);
	}
}
