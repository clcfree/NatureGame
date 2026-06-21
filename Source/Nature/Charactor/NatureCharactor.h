#pragma once

#include "AbilitySystemInterface.h"
#include "ModularCharacter.h"
#include "NatureHealthComponent.h"
#include "NaturePawnExtensionComponent.h"
#include "NatureCharactor.generated.h"

UCLASS(MinimalAPI, Config = Game, Meta = (ShortTooltip = "The base character pawn class used by this project."))
class ANatureCharacter : public AModularCharacter, public IAbilitySystemInterface, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	NATURE_API ANatureCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	
	UFUNCTION(BlueprintCallable, Category = "Nature|Character")
	NATURE_API ANaturePlayerController* GetNaturePlayerController() const;
	
	UFUNCTION(BlueprintCallable, Category = "Nature|Character")
	NATURE_API ANaturePlayerState* GetNaturePlayerState() const;
	
	UFUNCTION(BlueprintCallable, Category = "Nature|Character")
	NATURE_API UNatureAbilitySystemComponent* GetNatureAbilitySystemComponent() const;
	NATURE_API virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	NATURE_API virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;
	NATURE_API virtual bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const override;
	NATURE_API virtual bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
	NATURE_API virtual bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override;
	
	NATURE_API void ToggleCrouch();

	//~AActor interface
	NATURE_API virtual void PreInitializeComponents() override;
	NATURE_API virtual void BeginPlay() override;
	NATURE_API virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	NATURE_API virtual void Reset() override;
	//~End of AActor interface
	
	//~APawn interface
	NATURE_API virtual void NotifyControllerChanged() override;
	//~End of APawn interface
	
	/** Handle landings to reset dash and advanced jump state */
	NATURE_API virtual void Landed(const FHitResult& Hit) override;

protected:
	NATURE_API virtual void OnAbilitySystemInitialized();
	NATURE_API virtual void OnAbilitySystemUninitialized();
	
	NATURE_API virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	NATURE_API virtual void PossessedBy(AController* NewController) override;
	NATURE_API virtual void UnPossessed() override;
	
	NATURE_API void InitializeGameplayTags();
	
	// Begins the death sequence for the character (disables collision, disables movement, etc...)
	UFUNCTION()
	NATURE_API virtual void OnDeathStarted(AActor* OwningActor);

	// Ends the death sequence for the character (detaches controller, destroys pawn, etc...)
	UFUNCTION()
	NATURE_API virtual void OnDeathFinished(AActor* OwningActor);

	NATURE_API void DisableMovementAndCollision();
	NATURE_API void DestroyDueToDeath();
	NATURE_API void UninitAndDestroy();

	// Called when the death sequence for the character has completed
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="OnDeathFinished"))
	NATURE_API void K2_OnDeathFinished();
	
	NATURE_API void SetMovementModeTag(EMovementMode MovementMode, uint8 CustomMovementMode, bool bTagEnabled);

	NATURE_API virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	NATURE_API virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	NATURE_API virtual bool CanJumpInternal_Implementation() const;
	
	NATURE_API virtual void FellOutOfWorld(const class UDamageType& dmgType) override;
private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nature|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNaturePawnExtensionComponent> PawnExtComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nature|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNatureCameraComponent> CameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Nature|Character", Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UNatureHealthComponent> HealthComponent;
};