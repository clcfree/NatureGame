#pragma once
#include "CommonLocalPlayer.h"
#include "Nature/Settings/NatureSettingsLocal.h"
#include "Nature/Settings/NatureSettingsShared.h"

#include "NatureLocalPlayer.generated.h"

UCLASS()
class  UNatureLocalPlayer : public UCommonLocalPlayer
{
	GENERATED_BODY()

public:
	UNatureLocalPlayer();
	
	/** Gets the shared setting for this player, this is read using the save game system so may not be correct until after user login */
	UFUNCTION()
	NATURE_API UNatureSettingsShared* GetSharedSettings() const;
	UFUNCTION()
	NATURE_API UNatureSettingsLocal* GetLocalSettings() const;
private:
	UPROPERTY(Transient)
	mutable TObjectPtr<UNatureSettingsShared> SharedSettings;
};