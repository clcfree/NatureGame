// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureExperienceManager.h"
#include "Engine/Engine.h"
#include "Subsystems/SubsystemCollection.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureExperienceManager)


void UNatureExperienceManager::OnPlayInEditorBegun()
{
	ensure(GameFeaturePluginRequestCountMap.IsEmpty());
	GameFeaturePluginRequestCountMap.Empty();
}

void UNatureExperienceManager::NotifyOfPluginActivation(const FString PluginURL)
{
	if (GIsEditor)
	{
		UNatureExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<UNatureExperienceManager>();
		check(ExperienceManagerSubsystem);

		// 记录请求激活该插件的会话数量；并发加载和激活请求由计数统一处理。
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindOrAdd(PluginURL);
		++Count;
	}
}

bool UNatureExperienceManager::RequestToDeactivatePlugin(const FString PluginURL)
{
	if (GIsEditor)
	{
		UNatureExperienceManager* ExperienceManagerSubsystem = GEngine->GetEngineSubsystem<UNatureExperienceManager>();
		check(ExperienceManagerSubsystem);

		// 只有最后一个释放请求的会话才能真正停用插件。
		int32& Count = ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.FindChecked(PluginURL);
		--Count;

		if (Count == 0)
		{
			ExperienceManagerSubsystem->GameFeaturePluginRequestCountMap.Remove(PluginURL);
			return true;
		}

		return false;
	}

	return true;
}

