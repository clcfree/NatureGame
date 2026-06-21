// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Subsystems/EngineSubsystem.h"
#include "NatureExperienceManager.generated.h"

/** Experience 管理器，主要用于在多个 PIE 会话之间协调 Game Feature 插件状态。 */
UCLASS(MinimalAPI)
class UNatureExperienceManager : public UEngineSubsystem
{
	GENERATED_BODY()

public:
#if WITH_EDITOR
	/** 新的 PIE 会话开始时清理编辑器内的 Experience 跟踪状态。 */
	NATURE_API void OnPlayInEditorBegun();

	/** 记录指定 Game Feature 插件被 PIE 会话请求激活。 */
	static void NotifyOfPluginActivation(const FString PluginURL);
	/** 请求停用指定 Game Feature 插件，并返回当前是否允许停用。 */
	static bool RequestToDeactivatePlugin(const FString PluginURL);
#else
	/** 非编辑器环境下无需记录插件激活请求。 */
	static void NotifyOfPluginActivation(const FString PluginURL) {}
	/** 非编辑器环境下始终允许停用插件。 */
	static bool RequestToDeactivatePlugin(const FString PluginURL) { return true; }
#endif

private:
	/** 每个 Game Feature 插件的激活请求计数，用于 PIE 中的先启后停管理。 */
	TMap<FString, int32> GameFeaturePluginRequestCountMap;
};
