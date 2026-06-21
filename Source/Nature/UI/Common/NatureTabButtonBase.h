// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "NatureTabListWidgetBase.h"
#include "Nature/UI/Foundation/NatureButtonBase.h"

#include "NatureTabButtonBase.generated.h"

class UCommonLazyImage;
class UObject;
struct FFrame;
struct FSlateBrush;

UCLASS(MinimalAPI, Abstract, Blueprintable, meta = (DisableNativeTick))
class UNatureTabButtonBase : public UNatureButtonBase, public INatureTabButtonInterface
{
	GENERATED_BODY()

public:

	NATURE_API void SetIconFromLazyObject(TSoftObjectPtr<UObject> LazyObject);
	NATURE_API void SetIconBrush(const FSlateBrush& Brush);

protected:

	UFUNCTION()
	NATURE_API virtual void SetTabLabelInfo_Implementation(const FNatureTabDescriptor& TabLabelInfo) override;

private:

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonLazyImage> LazyImage_Icon;
};

