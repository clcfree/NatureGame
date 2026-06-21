// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInventoryPickupWidget.h"

#include "Blueprint/WidgetTree.h"
#include "CommonTileView.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Nature/Inventory/NatureInventoryItemDefinition.h"
#include "Nature/Inventory/NatureInventoryItemInstance.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureInventoryPickupWidget)

UNatureInventoryPickupWidget::UNatureInventoryPickupWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	InputConfig = ENatureWidgetInputMode::Menu;
	bIsFocusable = true;
	ToggleCloseKeys.Add(EKeys::Tab);
	ToggleCloseKeys.Add(EKeys::I);
}

void UNatureInventoryPickupWidget::SetInventoryComponent(UNatureInventoryPickupComponent* InInventoryComponent)
{
	InventoryComponent = InInventoryComponent;
	CachedRefreshSignature.Reset();
	RefreshInventoryView();
}

void UNatureInventoryPickupWidget::RefreshInventoryView()
{
	BindBlueprintWidgets();

	if (!InventoryTileViewWidget)
	{
		return;
	}

	if (!InventoryComponent.IsValid())
	{
		InventoryComponent = ResolveInventoryComponent();
	}

	if (!InventoryComponent.IsValid())
	{
		TileItems.Reset();
		InventoryTileViewWidget->SetListItems(TArray<UObject*>());
		if (SummaryTextBlock)
		{
			SummaryTextBlock->SetText(FText::FromString(TEXT("No inventory pickup component found on the owning pawn.")));
		}
		if (HintTextBlock)
		{
			HintTextBlock->SetText(FText::FromString(TEXT("Attach UNatureInventoryPickupComponent to the pawn, then reopen this widget.")));
		}
		UpdateEmptyState();
		CachedRefreshSignature = BuildRefreshSignature();
		return;
	}

	RebuildTileView();
	UpdateSummary();
	UpdateEmptyState();
	CachedRefreshSignature = BuildRefreshSignature();
}

void UNatureInventoryPickupWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BindBlueprintWidgets();
	if (!InventoryComponent.IsValid())
	{
		InventoryComponent = ResolveInventoryComponent();
	}
	RefreshInventoryView();
}

void UNatureInventoryPickupWidget::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (APlayerController* OwningPlayer = GetOwningPlayer())
	{
		if (!bHasPreviousShowMouseCursor)
		{
			bPreviousShowMouseCursor = OwningPlayer->bShowMouseCursor;
			bHasPreviousShowMouseCursor = true;
		}
		OwningPlayer->SetShowMouseCursor(true);
	}

	if (!InventoryComponent.IsValid())
	{
		InventoryComponent = ResolveInventoryComponent();
	}

	CachedRefreshSignature.Reset();
	RefreshInventoryView();
}

void UNatureInventoryPickupWidget::NativeOnDeactivated()
{
	if (APlayerController* OwningPlayer = GetOwningPlayer())
	{
		if (bHasPreviousShowMouseCursor)
		{
			OwningPlayer->SetShowMouseCursor(bPreviousShowMouseCursor);
		}
	}

	bHasPreviousShowMouseCursor = false;

	Super::NativeOnDeactivated();
}

FReply UNatureInventoryPickupWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (ToggleCloseKeys.Contains(InKeyEvent.GetKey()))
	{
		DeactivateWidget();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UNatureInventoryPickupWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const FString NewSignature = BuildRefreshSignature();
	if (NewSignature != CachedRefreshSignature)
	{
		RefreshInventoryView();
	}
}

void UNatureInventoryPickupWidget::BindBlueprintWidgets()
{
	if (!WidgetTree)
	{
		return;
	}

	if (!InventoryTileViewWidget)
	{
		InventoryTileViewWidget = Cast<UCommonTileView>(WidgetTree->FindWidget(TEXT("InventoryTileView")));
		if (!InventoryTileViewWidget)
		{
			InventoryTileViewWidget = Cast<UCommonTileView>(WidgetTree->FindWidget(TEXT("GridPanel")));
		}
	}

	if (!SummaryTextBlock)
	{
		SummaryTextBlock = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("SummaryText")));
	}
	if (!HintTextBlock)
	{
		HintTextBlock = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("HintText")));
	}
	if (!EmptyStateTextBlock)
	{
		EmptyStateTextBlock = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("EmptyStateText")));
	}
}

void UNatureInventoryPickupWidget::RebuildTileView()
{
	if (!InventoryComponent.IsValid() || !InventoryTileViewWidget)
	{
		return;
	}

	TileItems.Reset();

	const TArray<FNatureInventoryPickupEntry> PlacedItems = InventoryComponent->GetPlacedItems();
	TileItems.Reserve(PlacedItems.Num());

	for (const FNatureInventoryPickupEntry& Entry : PlacedItems)
	{
		if (!IsValid(Entry.Instance))
		{
			continue;
		}

		UNatureInventoryPickupTileData* TileData = NewObject<UNatureInventoryPickupTileData>(this);
		TileData->X = Entry.Position.X;
		TileData->Y = Entry.Position.Y;
		TileData->bItemRotated = Entry.bRotated;
		TileData->ItemWidth = Entry.Size.Width;
		TileData->ItemHeight = Entry.Size.Height;
		TileData->ItemInstance = Entry.Instance;
		TileData->StackCount = InventoryComponent->GetItemStackCount(Entry.Instance);

		const TSubclassOf<UNatureInventoryItemDefinition> ItemDef = Entry.Instance->GetItemDef();
		if (const UNatureInventoryItemDefinition* ItemCDO = ItemDef ? GetDefault<UNatureInventoryItemDefinition>(ItemDef) : nullptr)
		{
			TileData->ItemDisplayName = ItemCDO->DisplayName;
		}
		else
		{
			TileData->ItemDisplayName = FText::FromString(TEXT("Unknown Item"));
		}

		TileItems.Add(TileData);
	}

	TArray<UObject*> ListItems;
	ListItems.Reserve(TileItems.Num());
	for (UNatureInventoryPickupTileData* TileItem : TileItems)
	{
		ListItems.Add(TileItem);
	}

	InventoryTileViewWidget->SetListItems(ListItems);
}

void UNatureInventoryPickupWidget::UpdateSummary()
{
	if (!InventoryComponent.IsValid() || !SummaryTextBlock)
	{
		return;
	}

	const FNatureInventoryPickupSize BackpackSize = InventoryComponent->GetBackpackSize();
	const TArray<FNatureInventoryPickupEntry> Entries = InventoryComponent->GetPlacedItems();

	int32 OccupiedCells = 0;
	for (const FNatureInventoryPickupEntry& Entry : Entries)
	{
		OccupiedCells += Entry.Size.Width * Entry.Size.Height;
	}

	const int32 TotalCells = BackpackSize.Width * BackpackSize.Height;
	const int32 FreeCells = FMath::Max(0, TotalCells - OccupiedCells);

	SummaryTextBlock->SetText(FText::FromString(FString::Printf(
		TEXT("Grid: %d x %d\nPlaced items: %d\nOccupied cells: %d / %d\nFree cells: %d"),
		BackpackSize.Width,
		BackpackSize.Height,
		Entries.Num(),
		OccupiedCells,
		TotalCells,
		FreeCells)));
}

void UNatureInventoryPickupWidget::UpdateEmptyState()
{
	if (!EmptyStateTextBlock)
	{
		return;
	}

	if (!InventoryComponent.IsValid())
	{
		EmptyStateTextBlock->SetText(FText::FromString(TEXT("The widget could not resolve an inventory pickup component from the owning player pawn.")));
		return;
	}

	const bool bHasItems = InventoryComponent->GetPlacedItems().Num() > 0;
	EmptyStateTextBlock->SetText(bHasItems
		? FText::FromString(TEXT(""))
		: FText::FromString(TEXT("The backpack is empty.")));
}

UNatureInventoryPickupComponent* UNatureInventoryPickupWidget::ResolveInventoryComponent() const
{
	if (APawn* OwningPawn = GetOwningPlayerPawn())
	{
		return OwningPawn->FindComponentByClass<UNatureInventoryPickupComponent>();
	}

	return nullptr;
}

FString UNatureInventoryPickupWidget::BuildRefreshSignature() const
{
	if (!InventoryComponent.IsValid())
	{
		return TEXT("NoInventory");
	}

	const FNatureInventoryPickupSize BackpackSize = InventoryComponent->GetBackpackSize();
	FString Signature = FString::Printf(TEXT("%dx%d"), BackpackSize.Width, BackpackSize.Height);

	for (const FNatureInventoryPickupEntry& Entry : InventoryComponent->GetPlacedItems())
	{
		Signature += FString::Printf(
			TEXT("|%s:%d,%d:%d,%d:%d:%d"),
			*GetNameSafe(Entry.Instance),
			Entry.Position.X,
			Entry.Position.Y,
			Entry.Size.Width,
			Entry.Size.Height,
			Entry.bRotated ? 1 : 0,
			InventoryComponent->GetItemStackCount(Entry.Instance));
	}

	return Signature;
}
