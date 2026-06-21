// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerState.h"
#include "Nature/AbilitySystem/NatureAbilitySystemComponent.h"
#include "Nature/Charactor/NaturePawnData.h"
#include "Nature/GameModes/NatureExperienceDefinition.h"
#include "Nature/System/GameplayTagStack.h"
#include "NaturePlayerState.generated.h"

class UNaturePawnData;
/**
 * 
 */
UCLASS(Config = Game, Meta = (ShortTooltip = "The base player state class used by this project."))
class NATURE_API ANaturePlayerState : public AModularPlayerState
{
	GENERATED_BODY()

public:
	 ANaturePlayerState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	//~AActor interface
	virtual void PostInitializeComponents() override;
	//~End of AActor interface
	
	UFUNCTION(BlueprintCallable, Category = "Nature|PlayerState")
	UNatureAbilitySystemComponent* GetNatureAbilitySystemComponent() const { return AbilitySystemComponent; }
	
	void SetPawnData(const UNaturePawnData* InPawnData);
	
	void SetAbilitySystemComponent(UNatureAbilitySystemComponent* InAbilitySystemComponent);
	
	// Adds a specified number of stacks to the tag (does nothing if StackCount is below 1)
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
	void AddStatTagStack(FGameplayTag Tag, int32 StackCount);

	// Removes a specified number of stacks from the tag (does nothing if StackCount is below 1)
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Teams)
	void RemoveStatTagStack(FGameplayTag Tag, int32 StackCount);

	// Returns the stack count of the specified tag (or 0 if the tag is not present)
	UFUNCTION(BlueprintCallable, Category=Teams)
	int32 GetStatTagStackCount(FGameplayTag Tag) const;

	// Returns true if there is at least one stack of the specified tag
	UFUNCTION(BlueprintCallable, Category=Teams)
	bool HasStatTag(FGameplayTag Tag) const;
	
	template <class T>
	const T* GetPawnData() const { return Cast<T>(PawnData); }
	static const FName NAME_NatureAbilityReady;
protected:

	TObjectPtr<const UNaturePawnData> PawnData;
	
private:
private:
	void OnExperienceLoaded(const UNatureExperienceDefinition* CurrentExperience);
	// The ability system component sub-object used by player characters.
	UPROPERTY(VisibleAnywhere, Category = "Nature|PlayerState")
	TObjectPtr<UNatureAbilitySystemComponent> AbilitySystemComponent;
	
	// Health attribute set used by this actor.
	UPROPERTY()
	TObjectPtr<const class UNatureHealthSet> HealthSet;
	// Combat attribute set used by this actor.
	UPROPERTY()
	TObjectPtr<const class UNatureCombatSet> CombatSet;
	
	UPROPERTY()
	FGameplayTagStackContainer StatTags;

};
