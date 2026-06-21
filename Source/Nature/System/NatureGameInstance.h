// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CommonGameInstance.h"

#include "NatureGameInstance.generated.h"


class ANaturePlayerController;
class UObject;

UCLASS(MinimalAPI, Config = Game)
class UNatureGameInstance : public UCommonGameInstance
{
	GENERATED_BODY()

public:

	NATURE_API UNatureGameInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	NATURE_API ANaturePlayerController* GetPrimaryPlayerController() const;

protected:

	NATURE_API virtual void Init() override;
};

