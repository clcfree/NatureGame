// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Containers/Ticker.h"
#include "GameUIManagerSubsystem.h"

#include "NatureUIManagerSubsystem.generated.h"

class FSubsystemCollectionBase;
class UObject;

/** 项目 UI 管理子系统，负责同步根 UI 布局和 HUD 可见性。 */
UCLASS()
class UNatureUIManagerSubsystem : public UGameUIManagerSubsystem
{
	GENERATED_BODY()

public:

	UNatureUIManagerSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	/** 每帧同步 UI 根布局状态。 */
	bool Tick(float DeltaTime);
	/** 根据 PlayerController 的 ShowHUD 状态同步根布局可见性。 */
	void SyncRootLayoutVisibilityToShowHUD();
	
	/** 注册到 FTSTicker 的 Tick 句柄。 */
	FTSTicker::FDelegateHandle TickHandle;
};
