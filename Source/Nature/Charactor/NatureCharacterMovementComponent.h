// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/CharacterMovementComponent.h"
#include "NativeGameplayTags.h"

#include "NatureCharacterMovementComponent.generated.h"


class UObject;
struct FFrame;

NATURE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Gameplay_MovementStopped);

/**
 * FNatureCharacterGroundInfo
 *
 *	Information about the ground under the character.  It only gets updated as needed.
 */
USTRUCT(BlueprintType)
struct FNatureCharacterGroundInfo
{
	GENERATED_BODY()

	FNatureCharacterGroundInfo()
		: LastUpdateFrame(0)
		, GroundDistance(0.0f)
	{}

	uint64 LastUpdateFrame;

	UPROPERTY(BlueprintReadOnly)
	FHitResult GroundHitResult;

	UPROPERTY(BlueprintReadOnly)
	float GroundDistance;
};


/**
 * UNatureCharacterMovementComponent
 *
 *	The base character movement component class used by this project.
 */
UCLASS(MinimalAPI, Config = Game)
class UNatureCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:

	NATURE_API UNatureCharacterMovementComponent(const FObjectInitializer& ObjectInitializer);

	NATURE_API virtual void SimulateMovement(float DeltaTime) override;

	NATURE_API virtual bool CanAttemptJump() const override;

	// Returns the current ground info.  Calling this will update the ground info if it's out of date.
	UFUNCTION(BlueprintCallable, Category = "Nature|CharacterMovement")
	NATURE_API const FNatureCharacterGroundInfo& GetGroundInfo();

	//~UMovementComponent interface
	NATURE_API virtual FRotator GetDeltaRotation(float DeltaTime) const override;
	NATURE_API virtual float GetMaxSpeed() const override;
	//~End of UMovementComponent interface

protected:

	NATURE_API virtual void InitializeComponent() override;

	// Cached ground info for the character.  Do not access this directly!  It's only updated when accessed via GetGroundInfo().
	FNatureCharacterGroundInfo CachedGroundInfo;
	//二段跳标记

};

