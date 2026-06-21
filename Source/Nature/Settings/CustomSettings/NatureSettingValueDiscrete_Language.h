// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameSettingValueDiscrete.h"

#include "NatureSettingValueDiscrete_Language.generated.h"



class FText;
class UObject;

UCLASS(MinimalAPI)
class UNatureSettingValueDiscrete_Language : public UGameSettingValueDiscrete
{
	GENERATED_BODY()
	
public:

	NATURE_API UNatureSettingValueDiscrete_Language();

	/** UGameSettingValue */
	NATURE_API virtual void StoreInitial() override;
	NATURE_API virtual void ResetToDefault() override;
	NATURE_API virtual void RestoreToInitial() override;

	/** UGameSettingValueDiscrete */
	NATURE_API virtual void SetDiscreteOptionByIndex(int32 Index) override;
	NATURE_API virtual int32 GetDiscreteOptionIndex() const override;
	NATURE_API virtual TArray<FText> GetDiscreteOptions() const override;

protected:
	/** UGameSettingValue */
	NATURE_API virtual void OnInitialized() override;
	NATURE_API virtual void OnApply() override;

protected:
	TArray<FString> AvailableCultureNames;
};

