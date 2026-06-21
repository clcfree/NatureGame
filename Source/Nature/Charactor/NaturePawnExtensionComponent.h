#pragma once

#include "NaturePawnData.h"
#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "Nature/AbilitySystem/NatureAbilitySystemComponent.h"
#include "NaturePawnExtensionComponent.generated.h"


UCLASS(Blueprintable, Meta=(BlueprintSpawnableComponent))
class UNaturePawnExtensionComponent : public UPawnComponent,public IGameFrameworkInitStateInterface
{
	GENERATED_BODY()

public:
	UNaturePawnExtensionComponent(const FObjectInitializer& ObjectInitializer);
	/** Returns the pawn extension component if one exists on the specified actor. */
	static NATURE_API const FName NAME_ActorFeatureName;
	
	//~ Begin IGameFrameworkInitStateInterface interface
	virtual FName GetFeatureName() const override { return NAME_ActorFeatureName; }
	NATURE_API virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const override;
	NATURE_API virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) override;
	NATURE_API virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
	NATURE_API virtual void CheckDefaultInitialization() override;
	//~ End IGameFrameworkInitStateInterface interface
	
	UFUNCTION(BlueprintPure, Category = "Nature|Pawn")
	static UNaturePawnExtensionComponent* FindPawnExtensionComponent(const AActor* Actor) { return (Actor ? Actor->FindComponentByClass<UNaturePawnExtensionComponent>() : nullptr); }
	
	/** Gets the pawn data, which is used to specify pawn properties in data */
	template <class T>
	const T* GetPawnData() const { return Cast<T>(PawnData); }
	
	/** 设置 pawn data */
	void SetPawnData(const UNaturePawnData* InPawnData);
	/** Should be called by the owning pawn to remove itself as the avatar of the ability system. */
	NATURE_API void UninitializeAbilitySystem();
	/** Should be called by the owning pawn to become the avatar of the ability system. */
	NATURE_API void InitializeAbilitySystem(UNatureAbilitySystemComponent* InASC, AActor* InOwnerActor);
	
	/** Gets the current ability system component, which may be owned by a different actor */
	UFUNCTION(BlueprintPure, Category = "Nature|Pawn")
	UNatureAbilitySystemComponent* GetNatureAbilitySystemComponent() const { return AbilitySystemComponent; }
	
	NATURE_API void HandleControllerChanged();
	NATURE_API void SetupPlayerInputComponent();
	
	/** Register with the OnAbilitySystemInitialized delegate and broadcast if our pawn has been registered with the ability system component */
	NATURE_API void OnAbilitySystemInitialized_RegisterAndCall(FSimpleMulticastDelegate::FDelegate Delegate);

	/** Register with the OnAbilitySystemUninitialized delegate fired when our pawn is removed as the ability system's avatar actor */
	NATURE_API void OnAbilitySystemUninitialized_Register(FSimpleMulticastDelegate::FDelegate Delegate);
protected:

	virtual void OnRegister() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	/** Delegate fired when our pawn becomes the ability system's avatar actor */
	FSimpleMulticastDelegate OnAbilitySystemInitialized;
	
	/** Delegate fired when our pawn is removed as the ability system's avatar actor */
	FSimpleMulticastDelegate OnAbilitySystemUninitialized;
	
	UPROPERTY(EditInstanceOnly, Category = "Nature|Pawn")
	TObjectPtr<const UNaturePawnData> PawnData;
	UPROPERTY(Transient)
	TObjectPtr<UNatureAbilitySystemComponent> AbilitySystemComponent;
	// UPROPERTY(Transient)
	// TObjectPtr<UNatureUIManagerSubsystem> NatureUIManagerSubsystem;
};