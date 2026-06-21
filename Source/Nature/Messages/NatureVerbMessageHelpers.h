// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"

#include "NatureVerbMessageHelpers.generated.h"

struct FGameplayCueParameters;
struct FNatureVerbMessage;

class APlayerController;
class APlayerState;
class UObject;
struct FFrame;


UCLASS(MinimalAPI)
class UNatureVerbMessageHelpers : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Nature")
	static NATURE_API APlayerState* GetPlayerStateFromObject(UObject* Object);

	UFUNCTION(BlueprintCallable, Category = "Nature")
	static NATURE_API APlayerController* GetPlayerControllerFromObject(UObject* Object);

	UFUNCTION(BlueprintCallable, Category = "Nature")
	static NATURE_API FGameplayCueParameters VerbMessageToCueParameters(const FNatureVerbMessage& Message);

	UFUNCTION(BlueprintCallable, Category = "Nature")
	static NATURE_API FNatureVerbMessage CueParametersToVerbMessage(const FGameplayCueParameters& Params);
};
