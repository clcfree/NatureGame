// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Components/PawnComponent.h"
#include "Nature/AbilitySystem/NatureAbilitySet.h"
#include "NatureEquipmentManagerComponent.generated.h"

class UActorComponent;
class UNatureAbilitySystemComponent;
class UNatureEquipmentDefinition;
class UNatureEquipmentInstance;
class UNatureEquipmentManagerComponent;
class UObject;
struct FFrame;
struct FNatureEquipmentList;

/** A single piece of applied equipment */
USTRUCT(BlueprintType)
struct FNatureAppliedEquipmentEntry
{
	GENERATED_BODY()

	FNatureAppliedEquipmentEntry()
	{}

	FString GetDebugString() const;

private:
	friend FNatureEquipmentList;
	friend UNatureEquipmentManagerComponent;

	// The equipment class that got equipped
	UPROPERTY()
	TSubclassOf<UNatureEquipmentDefinition> EquipmentDefinition;

	UPROPERTY()
	TObjectPtr<UNatureEquipmentInstance> Instance = nullptr;

	// Authority-only list of granted handles
	UPROPERTY()
	FNatureAbilitySet_GrantedHandles GrantedHandles;
};

/** List of applied equipment */
USTRUCT(BlueprintType)
struct FNatureEquipmentList
{
	GENERATED_BODY()

	FNatureEquipmentList()
		: OwnerComponent(nullptr)
	{
	}

	FNatureEquipmentList(UActorComponent* InOwnerComponent)
		: OwnerComponent(InOwnerComponent)
	{
	}

public:
	UNatureEquipmentInstance* AddEntry(TSubclassOf<UNatureEquipmentDefinition> EquipmentDefinition);
	void RemoveEntry(UNatureEquipmentInstance* Instance);

private:
	UNatureAbilitySystemComponent* GetAbilitySystemComponent() const;

	friend UNatureEquipmentManagerComponent;

private:
	// Replicated list of equipment entries
	UPROPERTY()
	TArray<FNatureAppliedEquipmentEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComponent;
};


/**
 * Manages equipment applied to a pawn
 */
UCLASS(MinimalAPI, BlueprintType, Const)
class UNatureEquipmentManagerComponent : public UPawnComponent
{
	GENERATED_BODY()

public:
	NATURE_API UNatureEquipmentManagerComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	NATURE_API UNatureEquipmentInstance* EquipItem(TSubclassOf<UNatureEquipmentDefinition> EquipmentDefinition);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	NATURE_API void UnequipItem(UNatureEquipmentInstance* ItemInstance);

	//~UActorComponent interface
	//virtual void EndPlay() override;
	NATURE_API virtual void InitializeComponent() override;
	NATURE_API virtual void UninitializeComponent() override;
	//~End of UActorComponent interface

	/** Returns the first equipped instance of a given type, or nullptr if none are found */
	UFUNCTION(BlueprintCallable, BlueprintPure)
	NATURE_API UNatureEquipmentInstance* GetFirstInstanceOfType(TSubclassOf<UNatureEquipmentInstance> InstanceType);

 	/** Returns all equipped instances of a given type, or an empty array if none are found */
 	UFUNCTION(BlueprintCallable, BlueprintPure)
	NATURE_API TArray<UNatureEquipmentInstance*> GetEquipmentInstancesOfType(TSubclassOf<UNatureEquipmentInstance> InstanceType) const;

	template <typename T>
	T* GetFirstInstanceOfType()
	{
		return (T*)GetFirstInstanceOfType(T::StaticClass());
	}
	
private:
	UPROPERTY()
	FNatureEquipmentList EquipmentList;
};
