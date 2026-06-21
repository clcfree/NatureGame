// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"

#include "NatureInventoryItemDefinition.generated.h"

template <typename T> class TSubclassOf;

class UNatureInventoryItemInstance;
struct FFrame;

//////////////////////////////////////////////////////////////////////

// Represents a fragment of an item definition
UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, Abstract)
class UNatureInventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(UNatureInventoryItemInstance* Instance) const {}
};

//////////////////////////////////////////////////////////////////////

/**
 * UNatureInventoryItemDefinition
 */
UCLASS(Blueprintable, Const, Abstract)
class UNatureInventoryItemDefinition : public UObject
{
	GENERATED_BODY()

public:
	UNatureInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display)
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Display, Instanced)
	TArray<TObjectPtr<UNatureInventoryItemFragment>> Fragments;

public:
	const UNatureInventoryItemFragment* FindFragmentByClass(TSubclassOf<UNatureInventoryItemFragment> FragmentClass) const;
};

//@TODO: Make into a subsystem instead?
UCLASS()
class UNatureInventoryFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	UFUNCTION(BlueprintCallable, meta=(DeterminesOutputType=FragmentClass))
	static const UNatureInventoryItemFragment* FindItemDefinitionFragment(TSubclassOf<UNatureInventoryItemDefinition> ItemDef, TSubclassOf<UNatureInventoryItemFragment> FragmentClass);
};
