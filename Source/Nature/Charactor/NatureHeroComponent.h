#pragma once

#include "GameplayAbilitySpecHandle.h"
#include "InputMappingContext.h"
#include "Components/GameFrameworkInitStateInterface.h"
#include "Components/PawnComponent.h"
#include "Nature/Input/NatureInputConfig.h"
#include "NatureHeroComponent.generated.h"

class UNatureCameraMode;

USTRUCT(BlueprintType)
struct FNatureInputMappingContextAndPriority
{
	GENERATED_BODY()

	// 输入映射上下文
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TSoftObjectPtr<UInputMappingContext> InputMapping;

	// 优先级(数值越高越优先)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	int32 Priority = 0;

	// 是否注册到用户设置(允许玩家自定义按键)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	bool bRegisterWithSettings = true;
};

UCLASS(Blueprintable, Meta=(BlueprintSpawnableComponent))
class NATURE_API UNatureHeroComponent : public UPawnComponent, public IGameFrameworkInitStateInterface
{
	GENERATED_BODY()
public:

	UNatureHeroComponent(const FObjectInitializer& ObjectInitializer);
	
	UFUNCTION(BlueprintPure, Category = "Nature|Hero")
	static UNatureHeroComponent* FindHeroComponent(const AActor* Actor) { return (Actor ? Actor->FindComponentByClass<UNatureHeroComponent>() : nullptr); }
	virtual void InitializePlayerInput(UInputComponent* PlayerInputComponent);
	
	/** Adds mode-specific input config */
	void AddAdditionalInputConfig(const UNatureInputConfig* InputConfig);

	/** Removes a mode-specific input config if it has been added */
	void RemoveAdditionalInputConfig(const UNatureInputConfig* InputConfig);
	
	/** True if this is controlled by a real player and has progressed far enough in initialization where additional input bindings can be added */
	bool IsReadyToBindInputs() const;
	
	/** Overrides the camera from an active gameplay ability */
	void SetAbilityCameraMode(TSubclassOf<UNatureCameraMode> CameraMode, const FGameplayAbilitySpecHandle& OwningSpecHandle);

	/** Clears the camera override if it is set */
	void ClearAbilityCameraMode(const FGameplayAbilitySpecHandle& OwningSpecHandle);
	
	/** The name of the extension event sent via UGameFrameworkComponentManager when ability inputs are ready to bind */
	static  const FName NAME_BindInputsNow;
	
	/** The name of this component-implemented feature */
	static  const FName NAME_ActorFeatureName;

	//~ Begin IGameFrameworkInitStateInterface interface
	virtual FName GetFeatureName() const override { return NAME_ActorFeatureName; }
	virtual bool CanChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) const override;
	virtual void HandleChangeInitState(UGameFrameworkComponentManager* Manager, FGameplayTag CurrentState, FGameplayTag DesiredState) override;
	virtual void OnActorInitStateChanged(const FActorInitStateChangedParams& Params) override;
	virtual void CheckDefaultInitialization() override;
	//~ End IGameFrameworkInitStateInterface interface
protected:

	virtual void OnRegister() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	virtual void Input_Move(const FInputActionValue& InputActionValue);
	virtual void Input_LookMouse(const FInputActionValue& InputActionValue);
	void Input_AbilityInputTagPressed(FGameplayTag InputTag);
	void Input_AbilityInputTagReleased(FGameplayTag InputTag);
	
	TSubclassOf<UNatureCameraMode> DetermineCameraMode() const;
	
protected:
	UPROPERTY(EditAnywhere, Category = "Input")
	TArray<FNatureInputMappingContextAndPriority> DefaultInputMappings;
	/** Camera mode set by an ability. */
	UPROPERTY()
	TSubclassOf<UNatureCameraMode> AbilityCameraMode;

	/** Spec handle for the last ability to set a camera mode. */
	FGameplayAbilitySpecHandle AbilityCameraModeOwningSpecHandle;
	
	/** True when player input bindings have been applied, will never be true for non - players */
	bool bReadyToBindInputs;
};