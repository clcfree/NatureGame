// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureGameplayAbility_FromEquipment.h"
#include "NatureEquipmentInstance.h"

#if WITH_EDITOR
#include "Misc/DataValidation.h"
#endif

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureGameplayAbility_FromEquipment)

UNatureGameplayAbility_FromEquipment::UNatureGameplayAbility_FromEquipment(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

UNatureEquipmentInstance* UNatureGameplayAbility_FromEquipment::GetAssociatedEquipment() const
{
	if (FGameplayAbilitySpec* Spec = UGameplayAbility::GetCurrentAbilitySpec())
	{
		return Cast<UNatureEquipmentInstance>(Spec->SourceObject.Get());
	}

	return nullptr;
}

// UNatureInventoryItemInstance* UNatureGameplayAbility_FromEquipment::GetAssociatedItem() const
// {
// 	if (UNatureEquipmentInstance* Equipment = GetAssociatedEquipment())
// 	{
// 		return Cast<UNatureInventoryItemInstance>(Equipment->GetInstigator());
// 	}
// 	return nullptr;
// }


#if WITH_EDITOR
EDataValidationResult UNatureGameplayAbility_FromEquipment::IsDataValid(FDataValidationContext& Context) const
{
	EDataValidationResult Result = Super::IsDataValid(Context);

PRAGMA_DISABLE_DEPRECATION_WARNINGS
	if (InstancingPolicy == EGameplayAbilityInstancingPolicy::NonInstanced)
PRAGMA_ENABLE_DEPRECATION_WARNINGS
	{
		Context.AddError(NSLOCTEXT("Nature", "EquipmentAbilityMustBeInstanced", "Equipment ability must be instanced"));
		Result = EDataValidationResult::Invalid;
	}

	return Result;
}

#endif
