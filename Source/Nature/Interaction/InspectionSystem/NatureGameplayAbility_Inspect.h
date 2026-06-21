// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Nature/AbilitySystem/Abilities/NatureGameplayAbility.h"
#include "NatureGameplayAbility_Inspect.generated.h"

class UNatureInspectionSystemComponent;

/**
 * 由交互系统触发的检视 Ability。
 * 它只负责从 GameplayEventData 中取出交互目标 Actor，并请求检视系统打开检视界面。
 */
UCLASS()
class NATURE_API UNatureGameplayAbility_Inspect : public UNatureGameplayAbility
{
	GENERATED_BODY()

public:
	UNatureGameplayAbility_Inspect(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** 读取 TriggerEventData.Target，并使用该目标启动检视流程。 */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

protected:
	/** 优先从 PlayerController 查找检视系统，其次查找受控 Pawn，最后回退到 AvatarActor。 */
	UNatureInspectionSystemComponent* ResolveInspectionSystemComponent() const;
};
