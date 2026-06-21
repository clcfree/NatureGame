// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayAbilitySpecHandle.h"
#include "Nature/Interaction/IInteractableTarget.h"
#include "Nature/Interaction/InteractionOption.h"

#include "NatureBackroomMaterialInteractable.generated.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UMaterialInterface;
class UMeshComponent;
class USceneComponent;
class UUserWidget;
class FLifetimeProperty;
struct FInteractionQuery;

USTRUCT()
struct FBackroomMaterialInteractableMaterialState
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TObjectPtr<UMeshComponent> MeshComponent = nullptr;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInterface>> OriginalMaterials;
};

UCLASS(Blueprintable)
class NATURE_API ANatureBackroomMaterialInteractable : public AActor, public IInteractableTarget, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ANatureBackroomMaterialInteractable();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Backroom|Interaction")
	void ApplyInteractionMaterial();

	UFUNCTION(BlueprintCallable, Category = "Backroom|Interaction")
	void RestoreInteractionMaterial();

	UFUNCTION(BlueprintPure, Category = "Backroom|Interaction")
	bool IsInteractionMaterialActive() const { return bInteractionMaterialActive; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnRep_InteractionMaterialActive();

	void InitializeInteractionAbility();
	void CacheMaterialStatesIfNeeded();
	void GatherTargetMeshComponents(TArray<UMeshComponent*>& OutMeshComponents) const;
	void SetInteractionMaterialActive(bool bActive);
	void ApplyInteractionMaterialToMeshes();
	void RestoreOriginalMaterials();
	void RefreshInteractionOption();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	TObjectPtr<USceneComponent> SceneRootComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	FText InteractionText = FText::FromString(TEXT("Interact"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	FText InteractionSubText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	TSoftClassPtr<UUserWidget> InteractionWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Backroom|Interaction")
	TSubclassOf<UGameplayAbility> InteractionAbilityClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	TArray<TObjectPtr<UMeshComponent>> TargetMeshComponents;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Backroom|Interaction")
	TObjectPtr<UMaterialInterface> InteractionMaterialOverride;

private:
	UPROPERTY(Transient)
	FInteractionOption InteractionOption;

	UPROPERTY(Transient)
	TArray<FBackroomMaterialInteractableMaterialState> CachedMaterialStates;

	UPROPERTY(ReplicatedUsing = OnRep_InteractionMaterialActive, Transient)
	bool bInteractionMaterialActive = false;

	FGameplayAbilitySpecHandle InteractionAbilityHandle;
};
