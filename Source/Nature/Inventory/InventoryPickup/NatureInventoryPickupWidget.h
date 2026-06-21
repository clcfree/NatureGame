// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Nature/Inventory/InventoryPickup/NatureInventoryPickupComponent.h"
#include "Nature/UI/NatureActivatableWidget.h"

#include "NatureInventoryPickupWidget.generated.h"

class UCommonTileView;
class UTextBlock;
class UNatureInventoryItemInstance;

UCLASS(BlueprintType)
class NATURE_API UNatureInventoryPickupTileData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 X = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 Y = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	bool bItemRotated = false;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 ItemWidth = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 ItemHeight = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	int32 StackCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	FText ItemDisplayName;

	UPROPERTY(BlueprintReadOnly, Category="Inventory|InventoryPickup")
	TObjectPtr<UNatureInventoryItemInstance> ItemInstance = nullptr;
};

UCLASS(BlueprintType)
class NATURE_API UNatureInventoryPickupWidget : public UNatureActivatableWidget
{
	GENERATED_BODY()

public:
	UNatureInventoryPickupWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	void SetInventoryComponent(UNatureInventoryPickupComponent* InInventoryComponent);

	UFUNCTION(BlueprintPure, Category="Inventory|InventoryPickup")
	UNatureInventoryPickupComponent* GetInventoryComponent() const { return InventoryComponent.Get(); }

	UFUNCTION(BlueprintCallable, Category="Inventory|InventoryPickup")
	void RefreshInventoryView();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	void BindBlueprintWidgets();
	void RebuildTileView();
	void UpdateSummary();
	void UpdateEmptyState();
	UNatureInventoryPickupComponent* ResolveInventoryComponent() const;
	FString BuildRefreshSignature() const;

	UPROPERTY(Transient)
	TWeakObjectPtr<UNatureInventoryPickupComponent> InventoryComponent;

	UPROPERTY(Transient)
	TObjectPtr<UCommonTileView> InventoryTileViewWidget;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> SummaryTextBlock;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> HintTextBlock;

	UPROPERTY(Transient)
	TObjectPtr<UTextBlock> EmptyStateTextBlock;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UNatureInventoryPickupTileData>> TileItems;

	UPROPERTY(EditDefaultsOnly, Category="Inventory|InventoryPickup|Input")
	TArray<FKey> ToggleCloseKeys;

	FString CachedRefreshSignature;
	bool bPreviousShowMouseCursor = false;
	bool bHasPreviousShowMouseCursor = false;
};
