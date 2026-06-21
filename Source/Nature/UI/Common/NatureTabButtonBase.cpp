// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureTabButtonBase.h"

#include "CommonLazyImage.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureTabButtonBase)

class UObject;
struct FSlateBrush;

void UNatureTabButtonBase::SetIconFromLazyObject(TSoftObjectPtr<UObject> LazyObject)
{
	if (LazyImage_Icon)
	{
		LazyImage_Icon->SetBrushFromLazyDisplayAsset(LazyObject);
	}
}

void UNatureTabButtonBase::SetIconBrush(const FSlateBrush& Brush)
{
	if (LazyImage_Icon)
	{
		LazyImage_Icon->SetBrush(Brush);
	}
}

void UNatureTabButtonBase::SetTabLabelInfo_Implementation(const FNatureTabDescriptor& TabLabelInfo)
{
	SetButtonText(TabLabelInfo.TabText);
	SetIconBrush(TabLabelInfo.IconBrush);
}

