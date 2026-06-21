// Fill out your copyright notice in the Description page of Project Settings.

#include "NaturePlayerState.h"

#include "Components/GameFrameworkComponentManager.h"
#include "Nature/NatureLogChannels.h"
#include "Nature/AbilitySystem/Attributes/NatureCombatSet.h"
#include "Nature/AbilitySystem/Attributes/NatureHealthSet.h"
#include "Nature/Charactor/NaturePawnData.h"
#include "Nature/GameModes/NatureGameMode.h"

const FName ANaturePlayerState::NAME_NatureAbilityReady("NatureAbilitiesReady");

ANaturePlayerState::ANaturePlayerState(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AbilitySystemComponent = ObjectInitializer.CreateDefaultSubobject<UNatureAbilitySystemComponent>(this, TEXT("AbilitySystemComponent"));
	
	// These attribute sets will be detected by AbilitySystemComponent::InitializeComponent. Keeping a reference so that the sets don't get garbage collected before that.
	HealthSet = CreateDefaultSubobject<UNatureHealthSet>(TEXT("HealthSet"));
	CombatSet = CreateDefaultSubobject<UNatureCombatSet>(TEXT("CombatSet"));
}

void ANaturePlayerState::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	check(AbilitySystemComponent);
	AbilitySystemComponent->InitAbilityActorInfo(this, GetPawn());

	UWorld* World = GetWorld();
	if (World && World->IsGameWorld() && World->GetNetMode() != NM_Client)
	{
		AGameStateBase* GameState = GetWorld()->GetGameState();
		check(GameState);
		UNatureExperienceManagerComponent* ExperienceComponent = GameState->FindComponentByClass<UNatureExperienceManagerComponent>();
		check(ExperienceComponent);
		ExperienceComponent->CallOrRegister_OnExperienceLoaded(FOnNatureExperienceLoaded::FDelegate::CreateUObject(this, &ThisClass::OnExperienceLoaded));
	}
}

void ANaturePlayerState::SetPawnData(const UNaturePawnData* InPawnData)
{
	check(InPawnData);

	if (GetLocalRole() != ROLE_Authority)
	{
		return;
	}

	if (PawnData)
	{
		UE_LOG(LogNature, Error, TEXT("Trying to set PawnData [%s] on player state [%s] that already has valid PawnData [%s]."), *GetNameSafe(InPawnData), *GetNameSafe(this), *GetNameSafe(PawnData));
		return;
	}

	PawnData = InPawnData;

	for (const UNatureAbilitySet* AbilitySet : PawnData->AbilitySets)
	{
		if (AbilitySet)
		{
			AbilitySet->GiveToAbilitySystem(AbilitySystemComponent, nullptr);
		}
	}

	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(this, NAME_NatureAbilityReady);
}

void ANaturePlayerState::SetAbilitySystemComponent(UNatureAbilitySystemComponent* InAbilitySystemComponent)
{
	AbilitySystemComponent = InAbilitySystemComponent;
}

void ANaturePlayerState::OnExperienceLoaded(const UNatureExperienceDefinition* /*CurrentExperience*/)
{
	if (ANatureGameMode* NatureGameMode = GetWorld()->GetAuthGameMode<ANatureGameMode>())
	{
		if (const UNaturePawnData* NewPawnData = NatureGameMode->GetPawnDataForController(GetOwningController()))
		{
			SetPawnData(NewPawnData);
		}
		else
		{
			UE_LOG(LogNature, Error, TEXT("ANaturePlayerState::OnExperienceLoaded(): Unable to find PawnData to initialize player state [%s]!"), *GetNameSafe(this));
		}
	}
}

void ANaturePlayerState::AddStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.AddStack(Tag, StackCount);
}

void ANaturePlayerState::RemoveStatTagStack(FGameplayTag Tag, int32 StackCount)
{
	StatTags.RemoveStack(Tag, StackCount);
}

int32 ANaturePlayerState::GetStatTagStackCount(FGameplayTag Tag) const
{
	return StatTags.GetStackCount(Tag);
}

bool ANaturePlayerState::HasStatTag(FGameplayTag Tag) const
{
	return StatTags.ContainsTag(Tag);
}