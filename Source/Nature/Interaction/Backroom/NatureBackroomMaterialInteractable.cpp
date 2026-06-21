// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureBackroomMaterialInteractable.h"

#include "AbilitySystemComponent.h"
#include "Components/MeshComponent.h"
#include "Components/SceneComponent.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "NatureGameplayAbility_BackroomInteractMaterial.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureBackroomMaterialInteractable)

ANatureBackroomMaterialInteractable::ANatureBackroomMaterialInteractable()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	SceneRootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRootComponent);

	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	InteractionAbilityClass = UNatureGameplayAbility_BackroomInteractMaterial::StaticClass();
}

UAbilitySystemComponent* ANatureBackroomMaterialInteractable::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ANatureBackroomMaterialInteractable::GatherInteractionOptions(const FInteractionQuery& InteractQuery,
	FInteractionOptionBuilder& InteractionBuilder)
{
	RefreshInteractionOption();

	if (!InteractionOption.TargetAbilitySystem || !InteractionOption.TargetInteractionAbilityHandle.IsValid())
	{
		return;
	}

	InteractionBuilder.AddInteractionOption(InteractionOption);
}

void ANatureBackroomMaterialInteractable::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANatureBackroomMaterialInteractable, bInteractionMaterialActive);
}

void ANatureBackroomMaterialInteractable::ApplyInteractionMaterial()
{
	SetInteractionMaterialActive(true);
}

void ANatureBackroomMaterialInteractable::RestoreInteractionMaterial()
{
	SetInteractionMaterialActive(false);
}

void ANatureBackroomMaterialInteractable::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}

	InitializeInteractionAbility();
	RefreshInteractionOption();
}

void ANatureBackroomMaterialInteractable::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RestoreOriginalMaterials();
	bInteractionMaterialActive = false;

	Super::EndPlay(EndPlayReason);
}

void ANatureBackroomMaterialInteractable::OnRep_InteractionMaterialActive()
{
	if (bInteractionMaterialActive)
	{
		ApplyInteractionMaterialToMeshes();
		return;
	}

	RestoreOriginalMaterials();
}

void ANatureBackroomMaterialInteractable::InitializeInteractionAbility()
{
	if (!AbilitySystemComponent || !InteractionAbilityClass)
	{
		return;
	}

	// GiveAbility for an InstancedPerActor ability must not run during actor construction.
	if (!HasActorBegunPlay())
	{
		return;
	}

	if (InteractionAbilityHandle.IsValid())
	{
		return;
	}

	if (HasAuthority())
	{
		FGameplayAbilitySpec AbilitySpec(InteractionAbilityClass, 1, INDEX_NONE, this);
		InteractionAbilityHandle = AbilitySystemComponent->GiveAbility(AbilitySpec);
		return;
	}

	if (FGameplayAbilitySpec* AbilitySpec = AbilitySystemComponent->FindAbilitySpecFromClass(InteractionAbilityClass))
	{
		InteractionAbilityHandle = AbilitySpec->Handle;
	}
}

void ANatureBackroomMaterialInteractable::CacheMaterialStatesIfNeeded()
{
	if (CachedMaterialStates.Num() > 0)
	{
		return;
	}

	TArray<UMeshComponent*> MeshComponents;
	GatherTargetMeshComponents(MeshComponents);

	for (UMeshComponent* MeshComponent : MeshComponents)
	{
		if (!MeshComponent)
		{
			continue;
		}

		FBackroomMaterialInteractableMaterialState& MaterialState = CachedMaterialStates.AddDefaulted_GetRef();
		MaterialState.MeshComponent = MeshComponent;

		const int32 MaterialSlotCount = MeshComponent->GetNumMaterials();
		MaterialState.OriginalMaterials.Reserve(MaterialSlotCount);
		for (int32 MaterialIndex = 0; MaterialIndex < MaterialSlotCount; ++MaterialIndex)
		{
			MaterialState.OriginalMaterials.Add(MeshComponent->GetMaterial(MaterialIndex));
		}
	}
}

void ANatureBackroomMaterialInteractable::GatherTargetMeshComponents(TArray<UMeshComponent*>& OutMeshComponents) const
{
	if (TargetMeshComponents.Num() > 0)
	{
		for (UMeshComponent* MeshComponent : TargetMeshComponents)
		{
			if (MeshComponent)
			{
				OutMeshComponents.AddUnique(MeshComponent);
			}
		}

		return;
	}

	GetComponents<UMeshComponent>(OutMeshComponents);
}

void ANatureBackroomMaterialInteractable::SetInteractionMaterialActive(bool bActive)
{
	if (bInteractionMaterialActive == bActive)
	{
		return;
	}

	bInteractionMaterialActive = bActive;

	if (bInteractionMaterialActive)
	{
		ApplyInteractionMaterialToMeshes();
		return;
	}

	RestoreOriginalMaterials();
}

void ANatureBackroomMaterialInteractable::ApplyInteractionMaterialToMeshes()
{
	if (!InteractionMaterialOverride)
	{
		return;
	}

	CacheMaterialStatesIfNeeded();

	for (const FBackroomMaterialInteractableMaterialState& MaterialState : CachedMaterialStates)
	{
		if (!MaterialState.MeshComponent)
		{
			continue;
		}

		const int32 MaterialSlotCount = MaterialState.MeshComponent->GetNumMaterials();
		for (int32 MaterialIndex = 0; MaterialIndex < MaterialSlotCount; ++MaterialIndex)
		{
			MaterialState.MeshComponent->SetMaterial(MaterialIndex, InteractionMaterialOverride);
		}
	}
}

void ANatureBackroomMaterialInteractable::RestoreOriginalMaterials()
{
	for (const FBackroomMaterialInteractableMaterialState& MaterialState : CachedMaterialStates)
	{
		if (!MaterialState.MeshComponent)
		{
			continue;
		}

		for (int32 MaterialIndex = 0; MaterialIndex < MaterialState.OriginalMaterials.Num(); ++MaterialIndex)
		{
			MaterialState.MeshComponent->SetMaterial(MaterialIndex, MaterialState.OriginalMaterials[MaterialIndex]);
		}
	}
}

void ANatureBackroomMaterialInteractable::RefreshInteractionOption()
{
	InitializeInteractionAbility();

	InteractionOption = FInteractionOption();
	InteractionOption.Text = InteractionText;
	InteractionOption.SubText = InteractionSubText;
	InteractionOption.InteractionWidgetClass = InteractionWidgetClass;
	InteractionOption.TargetAbilitySystem = AbilitySystemComponent;
	InteractionOption.TargetInteractionAbilityHandle = InteractionAbilityHandle;
}
