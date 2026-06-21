// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintAsyncActionBase.h"

#include "AsyncAction_ExperienceReady.generated.h"

class AGameStateBase;
class UNatureExperienceDefinition;
class UWorld;
struct FFrame;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FExperienceReadyAsyncDelegate);

/** 异步等待游戏状态有效并完成 Experience 加载，然后触发 OnReady 事件。 */
UCLASS()
class UAsyncAction_ExperienceReady : public UBlueprintAsyncActionBase
{
	GENERATED_UCLASS_BODY()

public:
	/** 等待当前 Experience 被确定并加载完成。 */
	UFUNCTION(BlueprintCallable, meta=(WorldContext = "WorldContextObject", BlueprintInternalUseOnly="true"))
	static UAsyncAction_ExperienceReady* WaitForExperienceReady(UObject* WorldContextObject);

	/** 蓝图异步节点激活后开始执行等待流程。 */
	virtual void Activate() override;

public:

	/** 当前 Experience 已确定并加载完成时触发的蓝图事件。 */
	UPROPERTY(BlueprintAssignable)
	FExperienceReadyAsyncDelegate OnReady;

private:
	/** 第一步：处理 GameState 已经可用的情况。 */
	void Step1_HandleGameStateSet(AGameStateBase* GameState);
	/** 第二步：监听 GameState 上的 Experience 加载状态。 */
	void Step2_ListenToExperienceLoading(AGameStateBase* GameState);
	/** 第三步：处理 Experience 加载完成回调。 */
	void Step3_HandleExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience);
	/** 第四步：广播准备完成事件并结束异步节点。 */
	void Step4_BroadcastReady();

	/** 等待流程使用的世界对象弱引用。 */
	TWeakObjectPtr<UWorld> WorldPtr;
};
