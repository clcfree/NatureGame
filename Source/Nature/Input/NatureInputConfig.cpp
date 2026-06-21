// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInputConfig.h"



#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInputConfig)


UNatureInputConfig::UNatureInputConfig(const FObjectInitializer& ObjectInitializer)
{
}

const UInputAction* UNatureInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (const FNatureInputAction& Action : NativeInputActions)
	{
		if (Action.InputAction && (Action.InputTag == InputTag))
		{
			return Action.InputAction;
		}
	}

	// if (bLogNotFound)
	// {
	// 	UE_LOG(LogNature, Error, TEXT("Can't find NativeInputAction for InputTag [%s] on InputConfig [%s]."), *InputTag.ToString(), *GetNameSafe(this));
	// }

	return nullptr;
}

const UInputAction* UNatureInputConfig::FindAbilityInputActionForTag(const FGameplayTag& InputTag, bool bLogNotFound) const
{
	for (const FNatureInputAction& Action : AbilityInputActions)
	{
		if (Action.InputAction && (Action.InputTag == InputTag))
		{
			return Action.InputAction;
		}
	}

	// if (bLogNotFound)
	// {
	// 	UE_LOG(LogNature, Error, TEXT("Can't find AbilityInputAction for InputTag [%s] on InputConfig [%s]."), *InputTag.ToString(), *GetNameSafe(this));
	// }

	return nullptr;
}
