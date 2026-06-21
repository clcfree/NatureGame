// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "GameFramework/InputDevicePropertyHandle.h"
#include "Nature/Equipment/NatureEquipmentInstance.h"

#include "NatureWeaponInstance.generated.h"


class UAnimInstance;
class UObject;
struct FFrame;
struct FGameplayTagContainer;
class UInputDeviceProperty;

/**
 * UNatureWeaponInstance
 *
 * A piece of equipment representing a weapon spawned and applied to a pawn
 */
UCLASS(MinimalAPI)
class UNatureWeaponInstance : public UNatureEquipmentInstance
{
	GENERATED_BODY()

public:
	NATURE_API UNatureWeaponInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~UNatureEquipmentInstance interface
	NATURE_API virtual void OnEquipped() override;
	NATURE_API virtual void OnUnequipped() override;
	//~End of UNatureEquipmentInstance interface

	UFUNCTION(BlueprintCallable)
	NATURE_API void UpdateFiringTime();

	// Returns how long it's been since the weapon was interacted with (fired or equipped)
	UFUNCTION(BlueprintPure)
	NATURE_API float GetTimeSinceLastInteractedWith() const;

protected:
	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Animation)
	// FNatureAnimLayerSelectionSet EquippedAnimSet;
	//
	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category=Animation)
	// FNatureAnimLayerSelectionSet UneuippedAnimSet;

	/**
	 * Device properties that should be applied while this weapon is equipped.
	 * These properties will be played in with the "Looping" flag enabled, so they will
	 * play continuously until this weapon is unequipped! 
	 */
	UPROPERTY(EditDefaultsOnly, Instanced, BlueprintReadOnly, Category = "Input Devices")
	TArray<TObjectPtr<UInputDeviceProperty>> ApplicableDeviceProperties;
	
	// Choose the best layer from EquippedAnimSet or UneuippedAnimSet based on the specified gameplay tags
	// UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Animation)
	// NATURE_API TSubclassOf<UAnimInstance> PickBestAnimLayer(bool bEquipped, const FGameplayTagContainer& CosmeticTags) const;

	/** Returns the owning Pawn's Platform User ID */
	UFUNCTION(BlueprintCallable)
	NATURE_API const FPlatformUserId GetOwningUserId() const;

	/** Callback for when the owning pawn of this weapon dies. Removes all spawned device properties. */
	UFUNCTION()
	NATURE_API void OnDeathStarted(AActor* OwningActor);

	/**
	 * Apply the ApplicableDeviceProperties to the owning pawn of this weapon.
	 * Populate the DevicePropertyHandles so that they can be removed later. This will
	 * Play the device properties in Looping mode so that they will share the lifetime of the
	 * weapon being Equipped.
	 */
	NATURE_API void ApplyDeviceProperties();

	/** Remove any device proeprties that were activated in ApplyDeviceProperties. */
	NATURE_API void RemoveDeviceProperties();

private:

	/** Set of device properties activated by this weapon. Populated by ApplyDeviceProperties */
	UPROPERTY(Transient)
	TSet<FInputDevicePropertyHandle> DevicePropertyHandles;

	double TimeLastEquipped = 0.0;
	double TimeLastFired = 0.0;
};

