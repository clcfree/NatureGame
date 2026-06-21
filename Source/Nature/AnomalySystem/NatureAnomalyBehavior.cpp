// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAnomalyBehavior.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAnomalyBehavior)

UWorld* UNatureAnomalyBehavior::GetWorld() const
{
	// 行为本身不是 Actor/Component，通过所属异常组件转发 World。
	if (const UNatureAnomalyComponent* Component = OwningComponent.Get())
	{
		return Component->GetWorld();
	}

	return nullptr;
}

void UNatureAnomalyBehavior::InitializeAnomaly(UNatureAnomalyComponent* InOwningComponent)
{
	// 记录运行时归属关系，后续行为可通过它访问 Owner 和 World。
	OwningComponent = InOwningComponent;
}

bool UNatureAnomalyBehavior::TriggerAnomaly()
{
	// 已激活的行为不重复触发，避免重复创建效果或覆盖原始状态。
	if (bActive)
	{
		return false;
	}

	// 先标记为激活，再调用具体效果，防止回调内部再次触发造成递归。
	bActive = true;
	OnAnomalyTriggered();
	return true;
}

bool UNatureAnomalyBehavior::StopAnomaly()
{
	// 未激活的行为不需要停止。
	if (!bActive)
	{
		return false;
	}

	// 先执行子类清理逻辑，再关闭激活标记。
	OnAnomalyStopped();
	bActive = false;
	return true;
}

void UNatureAnomalyBehavior::OnAnomalyTriggered_Implementation()
{
	// 基类默认不做具体效果，留给 C++ 子类或蓝图实现。
}

void UNatureAnomalyBehavior::OnAnomalyStopped_Implementation()
{
	// 基类默认不做清理，留给 C++ 子类或蓝图实现。
}
