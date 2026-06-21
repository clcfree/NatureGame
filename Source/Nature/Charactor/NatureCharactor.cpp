#include "NatureCharactor.h"

#include "NatureCharacterMovementComponent.h"
#include "NatureHeroComponent.h"
#include "Components/CapsuleComponent.h"
#include "Nature/NatureGameplayTags.h"
#include "Nature/Camera/NatureCameraComponent.h"

ANatureCharacter::ANatureCharacter(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer.SetDefaultSubobjectClass<UNatureCharacterMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	PawnExtComponent = CreateDefaultSubobject<UNaturePawnExtensionComponent>(TEXT("PawnExtensionComponent"));
	PawnExtComponent->OnAbilitySystemInitialized_RegisterAndCall(FSimpleMulticastDelegate::FDelegate::CreateUObject(this, &ThisClass::OnAbilitySystemInitialized));
	PawnExtComponent->OnAbilitySystemUninitialized_Register(FSimpleMulticastDelegate::FDelegate::CreateUObject(this, &ThisClass::OnAbilitySystemUninitialized));

	// set the jump max count to 3 so we can double jump and check for coyote time jumps
	JumpMaxCount = 3;
	
	CameraComponent = CreateDefaultSubobject<UNatureCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetRelativeLocation(FVector(-300.0f, 0.0f, 75.0f));
	
	HealthComponent = CreateDefaultSubobject<UNatureHealthComponent>(TEXT("HealthComponent"));
	HealthComponent->OnDeathStarted.AddDynamic(this, &ThisClass::OnDeathStarted);
	HealthComponent->OnDeathFinished.AddDynamic(this, &ThisClass::OnDeathFinished);
}

void ANatureCharacter::PreInitializeComponents()
{
	Super::PreInitializeComponents();
}

void ANatureCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ANatureCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ANatureCharacter::Reset()
{
	DisableMovementAndCollision();

	K2_OnReset();

	UninitAndDestroy();
}

void ANatureCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
}

ANaturePlayerController* ANatureCharacter::GetNaturePlayerController() const
{
	return Cast<ANaturePlayerController>(GetController());
}

ANaturePlayerState* ANatureCharacter::GetNaturePlayerState() const
{
	return CastChecked<ANaturePlayerState>(GetPlayerState(), ECastCheckedType::NullAllowed);
}

UNatureAbilitySystemComponent* ANatureCharacter::GetNatureAbilitySystemComponent() const
{
	return Cast<UNatureAbilitySystemComponent>(GetAbilitySystemComponent());
}

UAbilitySystemComponent* ANatureCharacter::GetAbilitySystemComponent() const
{
	if (PawnExtComponent == nullptr)
	{
		return nullptr;
	}

	return PawnExtComponent->GetNatureAbilitySystemComponent();
}

void ANatureCharacter::OnAbilitySystemInitialized()
{
	UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent();
	check(NatureASC);

	HealthComponent->InitializeWithAbilitySystem(NatureASC);

	InitializeGameplayTags();
}

void ANatureCharacter::OnAbilitySystemUninitialized()
{
	HealthComponent->UninitializeFromAbilitySystem();
}

void ANatureCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	PawnExtComponent->HandleControllerChanged();
}

void ANatureCharacter::UnPossessed()
{
	Super::UnPossessed();
	PawnExtComponent->HandleControllerChanged();
}

void ANatureCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PawnExtComponent->SetupPlayerInputComponent();
}

void ANatureCharacter::InitializeGameplayTags()
{
	// Clear tags that may be lingering on the ability system from the previous pawn.
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		for (const TPair<uint8, FGameplayTag>& TagMapping : NatureGameplayTags::MovementModeTagMap)
		{
			if (TagMapping.Value.IsValid())
			{
				NatureASC->SetLooseGameplayTagCount(TagMapping.Value, 0);
			}
		}

		for (const TPair<uint8, FGameplayTag>& TagMapping : NatureGameplayTags::CustomMovementModeTagMap)
		{
			if (TagMapping.Value.IsValid())
			{
				NatureASC->SetLooseGameplayTagCount(TagMapping.Value, 0);
			}
		}

		UNatureCharacterMovementComponent* NatureMoveComp = CastChecked<UNatureCharacterMovementComponent>(GetCharacterMovement());
		SetMovementModeTag(NatureMoveComp->MovementMode, NatureMoveComp->CustomMovementMode, true);
	}
}

void ANatureCharacter::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	if (const UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		NatureASC->GetOwnedGameplayTags(TagContainer);
	}
}

bool ANatureCharacter::HasMatchingGameplayTag(FGameplayTag TagToCheck) const
{
	if (const UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		return NatureASC->HasMatchingGameplayTag(TagToCheck);
	}

	return false;
}
bool ANatureCharacter::HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
	if (const UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		return NatureASC->HasAllMatchingGameplayTags(TagContainer);
	}

	return false;
}

bool ANatureCharacter::HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const
{
	if (const UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		return NatureASC->HasAnyMatchingGameplayTags(TagContainer);
	}

	return false;
}

void ANatureCharacter::FellOutOfWorld(const class UDamageType& dmgType)
{
	HealthComponent->DamageSelfDestruct(/*bFellOutOfWorld=*/ true);
}

void ANatureCharacter::OnDeathStarted(AActor*)
{
	DisableMovementAndCollision();
}

void ANatureCharacter::OnDeathFinished(AActor*)
{
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &ThisClass::DestroyDueToDeath);
}

void ANatureCharacter::DisableMovementAndCollision()
{
	if (GetController())
	{
		GetController()->SetIgnoreMoveInput(true);
	}

	UCapsuleComponent* CapsuleComp = GetCapsuleComponent();
	check(CapsuleComp);
	CapsuleComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CapsuleComp->SetCollisionResponseToAllChannels(ECR_Ignore);

	UNatureCharacterMovementComponent* NatureMoveComp = CastChecked<UNatureCharacterMovementComponent>(GetCharacterMovement());
	NatureMoveComp->StopMovementImmediately();
	NatureMoveComp->DisableMovement();
}

void ANatureCharacter::DestroyDueToDeath()
{
	K2_OnDeathFinished();

	UninitAndDestroy();
}

void ANatureCharacter::UninitAndDestroy()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		DetachFromControllerPendingDestroy();
		SetLifeSpan(0.1f);
	}

	// Uninitialize the ASC if we're still the avatar actor (otherwise another pawn already did it when they became the avatar actor)
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		if (NatureASC->GetAvatarActor() == this)
		{
			PawnExtComponent->UninitializeAbilitySystem();
		}
	}

	SetActorHiddenInGame(true);
}

// void ANatureCharacter::OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode)
// {
// 	Super::OnMovementModeChanged(PrevMovementMode, PreviousCustomMode);
//
// 	UNatureCharacterMovementComponent* NatureMoveComp = CastChecked<UNatureCharacterMovementComponent>(GetCharacterMovement());
//
// 	SetMovementModeTag(PrevMovementMode, PreviousCustomMode, false);
// 	SetMovementModeTag(NatureMoveComp->MovementMode, NatureMoveComp->CustomMovementMode, true);
// }

void ANatureCharacter::SetMovementModeTag(EMovementMode MovementMode, uint8 CustomMovementMode, bool bTagEnabled)
{
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		const FGameplayTag* MovementModeTag = nullptr;
		if (MovementMode == MOVE_Custom)
		{
			MovementModeTag = NatureGameplayTags::CustomMovementModeTagMap.Find(CustomMovementMode);
		}
		else
		{
			MovementModeTag = NatureGameplayTags::MovementModeTagMap.Find(MovementMode);
		}

		if (MovementModeTag && MovementModeTag->IsValid())
		{
			NatureASC->SetLooseGameplayTagCount(*MovementModeTag, (bTagEnabled ? 1 : 0));
		}
	}
}

void ANatureCharacter::ToggleCrouch()
{
	const UNatureCharacterMovementComponent* NatureMoveComp = CastChecked<UNatureCharacterMovementComponent>(GetCharacterMovement());

	if (IsCrouched() || NatureMoveComp->bWantsToCrouch)
	{
		UnCrouch();
	}
	else if (NatureMoveComp->IsMovingOnGround())
	{
		Crouch();
	}
}

void ANatureCharacter::OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		NatureASC->SetLooseGameplayTagCount(NatureGameplayTags::Status_Crouching, 1);
	}


	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
}

void ANatureCharacter::OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	if (UNatureAbilitySystemComponent* NatureASC = GetNatureAbilitySystemComponent())
	{
		NatureASC->SetLooseGameplayTagCount(NatureGameplayTags::Status_Crouching, 0);
	}

	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
}

bool ANatureCharacter::CanJumpInternal_Implementation() const
{
	// same as ACharacter's implementation but without the crouch check
	return JumpIsAllowedInternal();
}

void ANatureCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
}
