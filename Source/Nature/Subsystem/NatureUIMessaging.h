// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Messaging/CommonMessagingSubsystem.h"
#include "Templates/SubclassOf.h"
#include "UObject/SoftObjectPtr.h"

#include "NatureUIMessaging.generated.h"

class FSubsystemCollectionBase;
class UCommonGameDialog;
class UCommonGameDialogDescriptor;
class UObject;

/** CommonGame 消息子系统实现，负责显示确认和错误对话框。 */
UCLASS()
class UNatureUIMessaging : public UCommonMessagingSubsystem
{
	GENERATED_BODY()

public:
	UNatureUIMessaging() { }

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** 显示确认对话框。 */
	virtual void ShowConfirmation(UCommonGameDialogDescriptor* DialogDescriptor, FCommonMessagingResultDelegate ResultCallback = FCommonMessagingResultDelegate()) override;
	/** 显示错误对话框。 */
	virtual void ShowError(UCommonGameDialogDescriptor* DialogDescriptor, FCommonMessagingResultDelegate ResultCallback = FCommonMessagingResultDelegate()) override;

private:
	/** 已加载的确认对话框类。 */
	UPROPERTY()
	TSubclassOf<UCommonGameDialog> ConfirmationDialogClassPtr;

	/** 已加载的错误对话框类。 */
	UPROPERTY()
	TSubclassOf<UCommonGameDialog> ErrorDialogClassPtr;

	/** 配置中的确认对话框软类路径。 */
	UPROPERTY(config)
	TSoftClassPtr<UCommonGameDialog> ConfirmationDialogClass;

	/** 配置中的错误对话框软类路径。 */
	UPROPERTY(config)
	TSoftClassPtr<UCommonGameDialog> ErrorDialogClass;
};
