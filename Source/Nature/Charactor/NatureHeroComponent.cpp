#pragma once

#include "NatureHeroComponent.h"

#include "EnhancedInputSubsystems.h"
#include "NaturePawnExtensionComponent.h"
#include "Components/GameFrameworkComponentManager.h"
#include "Nature/Input/NatureInputComponent.h"
#include "Nature/Input/NatureInputConfig.h"
#include "Nature/Player/NatureLocalPlayer.h"
#include "Nature/Player/NaturePlayerController.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "Nature/NatureGameplayTags.h"
#include "Nature/Camera/NatureCameraComponent.h"
#include "Nature/Player/NaturePlayerState.h"

const FName UNatureHeroComponent::NAME_ActorFeatureName("Hero");
const FName UNatureHeroComponent::NAME_BindInputsNow("BindInputsNow");

UNatureHeroComponent::UNatureHeroComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{

}

void UNatureHeroComponent::OnRegister()
{
	Super::OnRegister();
	RegisterInitStateFeature();
}

void UNatureHeroComponent::BeginPlay()
{
	Super::BeginPlay();
	// Listen for when the pawn extension component changes init state
	BindOnActorInitStateChanged(UNaturePawnExtensionComponent::NAME_ActorFeatureName, FGameplayTag(), false);

	// Notifies that we are done spawning, then try the rest of initialization
	ensure(TryToChangeInitState(NatureGameplayTags::InitState_Spawned));
	CheckDefaultInitialization();
}

void UNatureHeroComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

bool UNatureHeroComponent::CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const
{
	check(Manager);

	APawn* Pawn = GetPawn<APawn>();

	if (!CurrentState.IsValid() && DesiredState == NatureGameplayTags::InitState_Spawned)
	{
		// As long as we have a real pawn, let us transition
		if (Pawn)
		{
			return true;
		}
	}
	else if (CurrentState == NatureGameplayTags::InitState_Spawned && DesiredState == NatureGameplayTags::InitState_DataAvailable)
	{
		// The player state is required.
		if (!GetPlayerState<ANaturePlayerState>())
		{
			return false;
		}

		// If we're authority or autonomous, we need to wait for a controller with registered ownership of the player state.
		if (Pawn->GetLocalRole() != ROLE_SimulatedProxy)
		{
			AController* Controller = GetController<AController>();

			const bool bHasControllerPairedWithPS = (Controller != nullptr) && \
				(Controller->PlayerState != nullptr) && \
				(Controller->PlayerState->GetOwner() == Controller);

			if (!bHasControllerPairedWithPS)
			{
				return false;
			}
		}

		const bool bIsLocallyControlled = Pawn->IsLocallyControlled();
		const bool bIsBot = Pawn->IsBotControlled();

		if (bIsLocallyControlled && !bIsBot)
		{
			ANaturePlayerController* NaturePC = GetController<ANaturePlayerController>();

			// The input component and local player is required when locally controlled.
			if (!Pawn->InputComponent || !NaturePC || !NaturePC->GetLocalPlayer())
			{
				return false;
			}
		}

		return true;
	}
	else if (CurrentState == NatureGameplayTags::InitState_DataAvailable && DesiredState == NatureGameplayTags::InitState_DataInitialized)
	{
		// Wait for player state and extension component
		ANaturePlayerState* NaturePS = GetPlayerState<ANaturePlayerState>();

		return NaturePS && Manager->HasFeatureReachedInitState(Pawn, UNaturePawnExtensionComponent::NAME_ActorFeatureName, NatureGameplayTags::InitState_DataInitialized);
	}
	else if (CurrentState == NatureGameplayTags::InitState_DataInitialized && DesiredState == NatureGameplayTags::InitState_GameplayReady)
	{
		// TODO add ability initialization checks?
		return true;
	}

	return false;
}

void UNatureHeroComponent::HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState)
{
	if (CurrentState == NatureGameplayTags::InitState_DataAvailable && DesiredState == NatureGameplayTags::InitState_DataInitialized)
	{
		APawn* Pawn = GetPawn<APawn>();
		ANaturePlayerState* NaturePS = GetPlayerState<ANaturePlayerState>();
		if (!ensure(Pawn && NaturePS))
		{
			return;
		}

		const UNaturePawnData* PawnData = nullptr;

		if (UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
		{
			PawnData = PawnExtComp->GetPawnData<UNaturePawnData>();

			// The player state holds the persistent data for this player (state that persists across deaths and multiple pawns).
			// The ability system component and attribute sets live on the player state.
			PawnExtComp->InitializeAbilitySystem(NaturePS->GetNatureAbilitySystemComponent(), NaturePS);
		}

		if (ANaturePlayerController* NaturePC = GetController<ANaturePlayerController>())
		{
			if (Pawn->InputComponent != nullptr)
			{
				InitializePlayerInput(Pawn->InputComponent);
			}
		}

		// Hook up the delegate for all pawns, in case we spectate later.
		if (PawnData)
		{
			if (UNatureCameraComponent* CameraComponent = UNatureCameraComponent::FindCameraComponent(Pawn))
			{
				CameraComponent->DetermineCameraModeDelegate.BindUObject(this, &ThisClass::DetermineCameraMode);
			}
		}
	}
}

void UNatureHeroComponent::OnActorInitStateChanged(const FActorInitStateChangedParams& Params)
{
	if (Params.FeatureName == UNaturePawnExtensionComponent::NAME_ActorFeatureName)
	{
		if (Params.FeatureState == NatureGameplayTags::InitState_DataInitialized)
		{
			// If the extension component says all all other components are initialized, try to progress to next state
			CheckDefaultInitialization();
		}
	}
}

void UNatureHeroComponent::CheckDefaultInitialization()
{
	static const TArray<FGameplayTag> StateChain = { NatureGameplayTags::InitState_Spawned, NatureGameplayTags::InitState_DataAvailable, NatureGameplayTags::InitState_DataInitialized, NatureGameplayTags::InitState_GameplayReady };

	// This will try to progress from spawned (which is only set in BeginPlay) through the data initialization stages until it gets to gameplay ready
	ContinueInitStateChain(StateChain);
}

bool UNatureHeroComponent::IsReadyToBindInputs() const
{
	return bReadyToBindInputs;
}

void UNatureHeroComponent::AddAdditionalInputConfig(const UNatureInputConfig* InputConfig)
{
	TArray<uint32> BindHandles;

	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return;
	}
	
	const APlayerController* PC = GetController<APlayerController>();
	check(PC);

	const ULocalPlayer* LP = PC->GetLocalPlayer();
	check(LP);

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(Subsystem);

	if (const UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		UNatureInputComponent* NatureIC = Pawn->FindComponentByClass<UNatureInputComponent>();
		if (ensureMsgf(NatureIC, TEXT("Unexpected Input Component class! The Gameplay Abilities will not be bound to their inputs. Change the input component to UNatureInputComponent or a subclass of it.")))
		{
			NatureIC->BindAbilityActions(InputConfig, this, &ThisClass::Input_AbilityInputTagPressed, &ThisClass::Input_AbilityInputTagReleased, /*out*/ BindHandles);
		}
	}
}

void UNatureHeroComponent::RemoveAdditionalInputConfig(const UNatureInputConfig* InputConfig)
{
	//@TODO: Implement me!
}

void UNatureHeroComponent::InitializePlayerInput(UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return;
	}
	
	const APlayerController* PC = GetController<APlayerController>();
	check(PC);
	
	const UNatureLocalPlayer* LP = Cast<UNatureLocalPlayer>(PC->GetLocalPlayer());
	check(LP);
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(Subsystem);
	
	Subsystem->ClearAllMappings();
	
	if (const UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (const UNaturePawnData* PawnData = PawnExtComp->GetPawnData<UNaturePawnData>())
		{
			if (const UNatureInputConfig* InputConfig = PawnData->InputConfig)
			{
				for (const FNatureInputMappingContextAndPriority& Mapping : DefaultInputMappings)
				{
					if (UInputMappingContext* IMC = Mapping.InputMapping.LoadSynchronous())
					{
						if (Mapping.bRegisterWithSettings)
						{
							if (UEnhancedInputUserSettings* Settings = Subsystem->GetUserSettings())
							{
								Settings->RegisterInputMappingContext(IMC);
							}
							
							FModifyContextOptions Options = {};
							Options.bIgnoreAllPressedKeysUntilRelease = false;
							// Actually add the config to the local player							
							Subsystem->AddMappingContext(IMC, Mapping.Priority, Options);
						}
					}
				}
	
				// The Nature Input Component has some additional functions to map Gameplay Tags to an Input Action.
				// If you want this functionality but still want to change your input component class, make it a subclass
				// of the UNatureInputComponent or modify this component accordingly.
				UNatureInputComponent* NatureIC = Cast<UNatureInputComponent>(PlayerInputComponent);
				if (ensureMsgf(NatureIC, TEXT("Unexpected Input Component class! The Gameplay Abilities will not be bound to their inputs. Change the input component to UNatureInputComponent or a subclass of it.")))
				{
					// Add the key mappings that may have been set by the player
					NatureIC->AddInputMappings(InputConfig, Subsystem);
	
					// This is where we actually bind and input action to a gameplay tag, which means that Gameplay Ability Blueprints will
					// be triggered directly by these input actions Triggered events. 
					TArray<uint32> BindHandles;
					NatureIC->BindAbilityActions(InputConfig, this, &ThisClass::Input_AbilityInputTagPressed, &ThisClass::Input_AbilityInputTagReleased, /*out*/ BindHandles);
					//
					NatureIC->BindNativeAction(InputConfig, NatureGameplayTags::InputTag_Move, ETriggerEvent::Triggered, this, &ThisClass::Input_Move, /*bLogIfNotFound=*/ false);
					NatureIC->BindNativeAction(InputConfig, NatureGameplayTags::InputTag_Look_Mouse, ETriggerEvent::Triggered, this, &ThisClass::Input_LookMouse, /*bLogIfNotFound=*/ false);
					// NatureIC->BindNativeAction(InputConfig, NatureGameplayTags::InputTag_Look_Stick, ETriggerEvent::Triggered, this, &ThisClass::Input_LookStick, /*bLogIfNotFound=*/ false);
					// NatureIC->BindNativeAction(InputConfig, NatureGameplayTags::InputTag_Crouch, ETriggerEvent::Triggered, this, &ThisClass::Input_Crouch, /*bLogIfNotFound=*/ false);
					// NatureIC->BindNativeAction(InputConfig, NatureGameplayTags::InputTag_AutoRun, ETriggerEvent::Triggered, this, &ThisClass::Input_AutoRun, /*bLogIfNotFound=*/ false);
				}
			}
		}
	}
	
	if (ensure(!bReadyToBindInputs))
	{
		bReadyToBindInputs = true;
	}
 
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(const_cast<APlayerController*>(PC), NAME_BindInputsNow);
	UGameFrameworkComponentManager::SendGameFrameworkComponentExtensionEvent(const_cast<APawn*>(Pawn), NAME_BindInputsNow);
}

void UNatureHeroComponent::Input_Move(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();
	AController* Controller = Pawn ? Pawn->GetController() : nullptr;
	// If the player has attempted to move again then cancel auto running
	if (ANaturePlayerController* NatureController = Cast<ANaturePlayerController>(Controller))
	{
		// NatureController->SetIsAutoRunning(false);
	}
	
	if (Controller)
	{
		const FVector2D Value = InputActionValue.Get<FVector2D>();
		const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

		if (Value.X != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
			Pawn->AddMovementInput(MovementDirection, Value.X);
		}

		if (Value.Y != 0.0f)
		{
			const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
			Pawn->AddMovementInput(MovementDirection, Value.Y);
		}
	}
}

void UNatureHeroComponent::Input_LookMouse(const FInputActionValue& InputActionValue)
{
	APawn* Pawn = GetPawn<APawn>();

	if (!Pawn)
	{
		return;
	}
	
	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		Pawn->AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		Pawn->AddControllerPitchInput(Value.Y);
	}
}

void UNatureHeroComponent::Input_AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (const APawn* Pawn = GetPawn<APawn>())
	{
		if (const UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
		{
			if (UNatureAbilitySystemComponent* NatureASC = PawnExtComp->GetNatureAbilitySystemComponent())
			{
				NatureASC->AbilityInputTagPressed(InputTag);
			}
		}	
	}
}

void UNatureHeroComponent::Input_AbilityInputTagReleased(FGameplayTag InputTag)
{
	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return;
	}

	if (const UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (UNatureAbilitySystemComponent* NatureASC = PawnExtComp->GetNatureAbilitySystemComponent())
		{
			NatureASC->AbilityInputTagReleased(InputTag);
		}
	}
}
TSubclassOf<UNatureCameraMode> UNatureHeroComponent::DetermineCameraMode() const
{
	if (AbilityCameraMode)
	{
		return AbilityCameraMode;
	}

	const APawn* Pawn = GetPawn<APawn>();
	if (!Pawn)
	{
		return nullptr;
	}

	if (UNaturePawnExtensionComponent* PawnExtComp = UNaturePawnExtensionComponent::FindPawnExtensionComponent(Pawn))
	{
		if (const UNaturePawnData* PawnData = PawnExtComp->GetPawnData<UNaturePawnData>())
		{
			return PawnData->DefaultCameraMode;
		}
	}

	return nullptr;
}

void UNatureHeroComponent::SetAbilityCameraMode(TSubclassOf<UNatureCameraMode> CameraMode, const FGameplayAbilitySpecHandle& OwningSpecHandle)
{
	if (CameraMode)
	{
		AbilityCameraMode = CameraMode;
		AbilityCameraModeOwningSpecHandle = OwningSpecHandle;
	}
}

void UNatureHeroComponent::ClearAbilityCameraMode(const FGameplayAbilitySpecHandle& OwningSpecHandle)
{
	if (AbilityCameraModeOwningSpecHandle == OwningSpecHandle)
	{
		AbilityCameraMode = nullptr;
		AbilityCameraModeOwningSpecHandle = FGameplayAbilitySpecHandle();
	}
}
