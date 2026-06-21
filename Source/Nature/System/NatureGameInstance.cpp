// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameInstance.h"

#include "Components/GameFrameworkComponentManager.h"
#include "Nature/NatureGameplayTags.h"
#include "Nature/Player/NaturePlayerController.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameInstance)

UNatureGameInstance::UNatureGameInstance(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UNatureGameInstance::Init()
{
	Super::Init();

	// Register our custom init states
	UGameFrameworkComponentManager* ComponentManager = GetSubsystem<UGameFrameworkComponentManager>(this);

	if (ensure(ComponentManager))
	{
		ComponentManager->RegisterInitState(NatureGameplayTags::InitState_Spawned, false, FGameplayTag());
		ComponentManager->RegisterInitState(NatureGameplayTags::InitState_DataAvailable, false, NatureGameplayTags::InitState_Spawned);
		ComponentManager->RegisterInitState(NatureGameplayTags::InitState_DataInitialized, false, NatureGameplayTags::InitState_DataAvailable);
		ComponentManager->RegisterInitState(NatureGameplayTags::InitState_GameplayReady, false, NatureGameplayTags::InitState_DataInitialized);
	}
}

ANaturePlayerController* UNatureGameInstance::GetPrimaryPlayerController() const
{
	return Cast<ANaturePlayerController>(Super::GetPrimaryPlayerController(false));
}
