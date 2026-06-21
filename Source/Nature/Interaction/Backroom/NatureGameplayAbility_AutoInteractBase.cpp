// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_AutoInteractBase.h"

#include "AbilitySystemComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "Nature/Interaction/IInteractableTarget.h"
#include "Nature/Interaction/InteractionQuery.h"
#include "Nature/Interaction/InteractionStatics.h"
#include "Nature/Physics/LyraCollisionChannels.h"
#include "NatureAutoInteractTriggerModeComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_AutoInteractBase)

UNatureGameplayAbility_AutoInteractBase::UNatureGameplayAbility_AutoInteractBase(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ActivationPolicy = ENatureAbilityActivationPolicy::OnSpawn;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UNatureGameplayAbility_AutoInteractBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			AutoInteractScanTimerHandle,
			this,
			&ThisClass::ScanAutoInteractTargets,
			InteractionScanRate,
			true);
	}
}

void UNatureGameplayAbility_AutoInteractBase::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AutoInteractScanTimerHandle);
	}

	OnAutoInteractionEnded();
	ResetTriggeredLatch();
	UpdateDisplayedOptions(TArray<FInteractionOption>());

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UNatureGameplayAbility_AutoInteractBase::OnAutoInteractionEnded()
{
}

void UNatureGameplayAbility_AutoInteractBase::ScanAutoInteractTargets()
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	UWorld* World = GetWorld();
	if (!AvatarActor || !World)
	{
		return;
	}

	FInteractionQuery InteractionQuery;
	BuildInteractionQuery(InteractionQuery);

	PerformAutoInteractionScan(InteractionQuery);
}

void UNatureGameplayAbility_AutoInteractBase::BuildInteractionQuery(FInteractionQuery& OutInteractionQuery) const
{
	OutInteractionQuery.RequestingAvatar = GetAvatarActorFromActorInfo();
	OutInteractionQuery.RequestingController = GetControllerFromActorInfo();
}

void UNatureGameplayAbility_AutoInteractBase::GatherFocusInteractionOptions(const FInteractionQuery& InteractionQuery,
	float ScanRange, TArray<FInteractionOption>& OutOptions) const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	UWorld* World = GetWorld();
	if (!AvatarActor || !World)
	{
		return;
	}

	FVector TraceStart = AvatarActor->GetActorLocation();
	FVector TraceDirection = AvatarActor->GetActorForwardVector();

	if (APlayerController* PlayerController = GetNaturePlayerControllerFromActorInfo())
	{
		FRotator ViewRotation;
		PlayerController->GetPlayerViewPoint(TraceStart, ViewRotation);
		TraceDirection = ViewRotation.Vector();
	}

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(UNatureGameplayAbility_AutoInteractBase_Focus), false);
	QueryParams.AddIgnoredActor(AvatarActor);

	const FVector TraceEnd = TraceStart + (TraceDirection * ScanRange);

	FHitResult HitResult;
	World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, Nature_TraceChannel_Interaction, QueryParams);

	TArray<TScriptInterface<IInteractableTarget>> InteractableTargets;
	UInteractionStatics::AppendInteractableTargetsFromHitResult(HitResult, InteractableTargets);

	GatherInteractionOptions(InteractionQuery, ENatureAutoInteractTriggerMode::Focus, InteractableTargets, OutOptions);
	SortOptionsByDistance(OutOptions);
}

void UNatureGameplayAbility_AutoInteractBase::GatherTouchInteractionOptions(const FInteractionQuery& InteractionQuery,
	float TriggerRadius, TArray<FInteractionOption>& OutOptions) const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	UWorld* World = GetWorld();
	if (!AvatarActor || !World)
	{
		return;
	}

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(UNatureGameplayAbility_AutoInteractBase_Touch), false);
	QueryParams.AddIgnoredActor(AvatarActor);

	TArray<FOverlapResult> OverlapResults;
	World->OverlapMultiByChannel(
		OverlapResults,
		AvatarActor->GetActorLocation(),
		FQuat::Identity,
		Nature_TraceChannel_Interaction,
		FCollisionShape::MakeSphere(TriggerRadius),
		QueryParams);

	TArray<TScriptInterface<IInteractableTarget>> InteractableTargets;
	UInteractionStatics::AppendInteractableTargetsFromOverlapResults(OverlapResults, InteractableTargets);

	GatherInteractionOptions(InteractionQuery, ENatureAutoInteractTriggerMode::Touch, InteractableTargets, OutOptions);
	SortOptionsByDistance(OutOptions);
}

void UNatureGameplayAbility_AutoInteractBase::GatherStandingInteractionOptions(const FInteractionQuery& InteractionQuery,
	float TraceDistance, TArray<FInteractionOption>& OutOptions) const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	UWorld* World = GetWorld();
	if (!AvatarActor || !World)
	{
		return;
	}

	float TraceDepth = TraceDistance;
	if (const ACharacter* Character = Cast<ACharacter>(AvatarActor))
	{
		TraceDepth += Character->GetSimpleCollisionHalfHeight();
	}

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(UNatureGameplayAbility_AutoInteractBase_Standing), false);
	QueryParams.AddIgnoredActor(AvatarActor);

	const FVector TraceStart = AvatarActor->GetActorLocation();
	const FVector TraceEnd = TraceStart - FVector(0.0f, 0.0f, TraceDepth);

	FHitResult HitResult;
	World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, Nature_TraceChannel_Interaction, QueryParams);

	TArray<TScriptInterface<IInteractableTarget>> InteractableTargets;
	UInteractionStatics::AppendInteractableTargetsFromHitResult(HitResult, InteractableTargets);

	GatherInteractionOptions(InteractionQuery, ENatureAutoInteractTriggerMode::Standing, InteractableTargets, OutOptions);
	SortOptionsByDistance(OutOptions);
}

void UNatureGameplayAbility_AutoInteractBase::GatherInteractionOptions(const FInteractionQuery& InteractionQuery,
	ENatureAutoInteractTriggerMode TriggerMode,
	const TArray<TScriptInterface<IInteractableTarget>>& InteractableTargets, TArray<FInteractionOption>& OutOptions) const
{
	for (const TScriptInterface<IInteractableTarget>& InteractableTarget : InteractableTargets)
	{
		TArray<FInteractionOption> CandidateOptions;
		FInteractionOptionBuilder OptionBuilder(InteractableTarget, CandidateOptions);
		InteractableTarget->GatherInteractionOptions(InteractionQuery, OptionBuilder);

		for (FInteractionOption& CandidateOption : CandidateOptions)
		{
			if (ResolveInteractionOption(CandidateOption, TriggerMode))
			{
				OutOptions.Add(CandidateOption);
			}
		}
	}
}

void UNatureGameplayAbility_AutoInteractBase::AppendUniqueOptions(TArray<FInteractionOption>& InOutOptions,
	const TArray<FInteractionOption>& OptionsToAppend) const
{
	for (const FInteractionOption& Option : OptionsToAppend)
	{
		if (!InOutOptions.Contains(Option))
		{
			InOutOptions.Add(Option);
		}
	}
}

void UNatureGameplayAbility_AutoInteractBase::SortOptionsByDistance(TArray<FInteractionOption>& InOutOptions) const
{
	const AActor* AvatarActor = GetAvatarActorFromActorInfo();
	if (!AvatarActor)
	{
		return;
	}

	const FVector AvatarLocation = AvatarActor->GetActorLocation();
	InOutOptions.Sort([this, AvatarLocation](const FInteractionOption& Left, const FInteractionOption& Right)
	{
		const AActor* LeftActor = GetInteractionActor(Left);
		const AActor* RightActor = GetInteractionActor(Right);

		const double LeftDistance = LeftActor ? FVector::DistSquared(AvatarLocation, LeftActor->GetActorLocation()) : TNumericLimits<double>::Max();
		const double RightDistance = RightActor ? FVector::DistSquared(AvatarLocation, RightActor->GetActorLocation()) : TNumericLimits<double>::Max();
		return LeftDistance < RightDistance;
	});
}

void UNatureGameplayAbility_AutoInteractBase::RefreshTriggeredLatch(const TArray<FInteractionOption>& DisplayOptions)
{
	TSet<FObjectKey> VisibleInteractionIdentities;
	for (const FInteractionOption& InteractionOption : DisplayOptions)
	{
		if (UObject* Identity = GetInteractionIdentity(InteractionOption))
		{
			VisibleInteractionIdentities.Add(FObjectKey(Identity));
		}
	}

	for (auto It = TriggeredInteractionLatch.CreateIterator(); It; ++It)
	{
		if (!VisibleInteractionIdentities.Contains(*It))
		{
			It.RemoveCurrent();
		}
	}
}

void UNatureGameplayAbility_AutoInteractBase::UpdateDisplayedOptions(const TArray<FInteractionOption>& DisplayOptions)
{
	if (!bShowInteractionIndicators)
	{
		CurrentOptions = DisplayOptions;
		return;
	}

	if (!(DisplayOptions == CurrentOptions))
	{
		UpdateInteractions(DisplayOptions);
	}
}

bool UNatureGameplayAbility_AutoInteractBase::TryTriggerFirstOption(const TArray<FInteractionOption>& CandidateOptions)
{
	for (const FInteractionOption& InteractionOption : CandidateOptions)
	{
		if (IsInteractionLatched(InteractionOption))
		{
			continue;
		}

		LatchInteraction(InteractionOption);
		TriggerInteractionOption(InteractionOption);
		return true;
	}

	return false;
}

void UNatureGameplayAbility_AutoInteractBase::TriggerInteractionOption(const FInteractionOption& InteractionOption)
{
	const TArray<FInteractionOption> SavedOptions = CurrentOptions;
	CurrentOptions.Reset();
	CurrentOptions.Add(InteractionOption);
	TriggerInteraction();
	CurrentOptions = SavedOptions;
}

bool UNatureGameplayAbility_AutoInteractBase::IsInteractionLatched(const FInteractionOption& InteractionOption) const
{
	if (UObject* Identity = GetInteractionIdentity(InteractionOption))
	{
		return TriggeredInteractionLatch.Contains(FObjectKey(Identity));
	}

	return false;
}

void UNatureGameplayAbility_AutoInteractBase::LatchInteraction(const FInteractionOption& InteractionOption)
{
	if (UObject* Identity = GetInteractionIdentity(InteractionOption))
	{
		TriggeredInteractionLatch.Add(FObjectKey(Identity));
	}
}

void UNatureGameplayAbility_AutoInteractBase::ResetTriggeredLatch()
{
	TriggeredInteractionLatch.Reset();
}

UObject* UNatureGameplayAbility_AutoInteractBase::GetInteractionIdentity(const FInteractionOption& InteractionOption) const
{
	if (AActor* InteractionActor = GetInteractionActor(InteractionOption))
	{
		return InteractionActor;
	}

	return InteractionOption.InteractableTarget.GetObject();
}

AActor* UNatureGameplayAbility_AutoInteractBase::GetInteractionActor(const FInteractionOption& InteractionOption) const
{
	return UInteractionStatics::GetActorFromInteractableTarget(InteractionOption.InteractableTarget);
}

bool UNatureGameplayAbility_AutoInteractBase::ResolveInteractionOption(FInteractionOption& InteractionOption,
	ENatureAutoInteractTriggerMode TriggerMode) const
{
	if (!DoesInteractionOptionAllowTriggerMode(InteractionOption, TriggerMode))
	{
		return false;
	}

	UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo();
	if (!AbilitySystem)
	{
		return false;
	}

	FGameplayAbilitySpec* InteractionAbilitySpec = nullptr;

	if (InteractionOption.TargetAbilitySystem && InteractionOption.TargetInteractionAbilityHandle.IsValid())
	{
		InteractionAbilitySpec = InteractionOption.TargetAbilitySystem->FindAbilitySpecFromHandle(InteractionOption.TargetInteractionAbilityHandle);
	}
	else if (InteractionOption.InteractionAbilityToGrant)
	{
		InteractionAbilitySpec = AbilitySystem->FindAbilitySpecFromClass(InteractionOption.InteractionAbilityToGrant);
		if (InteractionAbilitySpec)
		{
			InteractionOption.TargetAbilitySystem = AbilitySystem;
			InteractionOption.TargetInteractionAbilityHandle = InteractionAbilitySpec->Handle;
		}
	}

	if (!InteractionAbilitySpec || !InteractionAbilitySpec->Ability)
	{
		return false;
	}

	return InteractionAbilitySpec->Ability->CanActivateAbility(
		InteractionAbilitySpec->Handle,
		AbilitySystem->AbilityActorInfo.Get());
}

bool UNatureGameplayAbility_AutoInteractBase::DoesInteractionOptionAllowTriggerMode(
	const FInteractionOption& InteractionOption, ENatureAutoInteractTriggerMode TriggerMode) const
{
	const AActor* InteractionActor = GetInteractionActor(InteractionOption);
	if (const UNatureAutoInteractTriggerModeComponent* TriggerModeComponent =
		InteractionActor ? InteractionActor->FindComponentByClass<UNatureAutoInteractTriggerModeComponent>() : nullptr)
	{
		return TriggerModeComponent->AllowsTriggerMode(TriggerMode);
	}

	return true;
}
