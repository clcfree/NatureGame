// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Engine/DataAsset.h"
#include "Nature/AbilitySystem/NatureAbilitySet.h"
#include "Nature/Camera/NatureCameraMode.h"
#include "Nature/Input/NatureInputConfig.h"

#include "NaturePawnData.generated.h"

class APawn;
class UObject;
class UNatureAbilitySet;


/**
 */
UCLASS(BlueprintType, Const, Meta = (DisplayName = "Nature Pawn Data", ShortTooltip = "Data asset used to define a Pawn."))
class NATURE_API UNaturePawnData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	UNaturePawnData(const FObjectInitializer& ObjectInitializer);

public:

	// Class to instantiate for this pawn (should usually derive from ANaturePawn or ANatureCharacter).
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Nature|Pawn")
	TSubclassOf<APawn> PawnClass;

	// // Ability sets to grant to this pawn's ability system.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Nature|Abilities")
	TArray<TObjectPtr<UNatureAbilitySet>> AbilitySets;
	//
	// // What mapping of ability tags to use for actions taking by this pawn
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Nature|Abilities")
	TObjectPtr<UNatureAbilityTagRelationshipMapping> TagRelationshipMapping;
	//
	// Input configuration used by player controlled pawns to create input mappings and bind input actions.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Nature|Input")
	TObjectPtr<UNatureInputConfig> InputConfig;
	//
	// // Default camera mode used by player controlled pawns.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Nature|Camera")
	TSubclassOf<UNatureCameraMode> DefaultCameraMode;
};