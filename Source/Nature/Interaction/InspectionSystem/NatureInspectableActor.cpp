// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureInspectableActor.h"

#include "Components/StaticMeshComponent.h"
#include "NatureGameplayAbility_Inspect.h"

ANatureInspectableActor::ANatureInspectableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	DisplayMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DisplayMesh"));
	SetRootComponent(DisplayMeshComponent);

	InteractionConfig.AbilityClass = UNatureGameplayAbility_Inspect::StaticClass();
	RefreshInteractionOption();
}

void ANatureInspectableActor::GatherInteractionOptions(const FInteractionQuery& InteractQuery, FInteractionOptionBuilder& InteractionBuilder)
{
	// 没有可预览网格时，不向交互系统暴露检视选项。
	if (!BuildInspectionData().IsValid())
	{
		return;
	}

	RefreshInteractionOption();
	InteractionBuilder.AddInteractionOption(InteractionOption);
}

void ANatureInspectableActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	RefreshInteractionOption();
}

void ANatureInspectableActor::PostLoad()
{
	Super::PostLoad();
	RefreshInteractionOption();
}

FNatureInspectionData ANatureInspectableActor::BuildInspectionData() const
{
	FNatureInspectionData BuiltInspectionData;
	BuiltInspectionData.StaticMesh = ResolveInspectionMesh();
	BuiltInspectionData.Config = InspectionConfig;
	// 防止设计师在 Details 面板中把最大缩放设置得小于最小缩放。
	BuiltInspectionData.Config.MaxZoomMultiplier = FMath::Max(InspectionConfig.MaxZoomMultiplier, InspectionConfig.MinZoomMultiplier);
	return BuiltInspectionData;
}

UStaticMesh* ANatureInspectableActor::ResolveInspectionMesh() const
{
	return DisplayMeshComponent ? DisplayMeshComponent->GetStaticMesh() : nullptr;
}

void ANatureInspectableActor::RefreshInteractionOption()
{
	InteractionOption = FInteractionOption();
	InteractionOption.Text = InteractionConfig.Text;
	InteractionOption.SubText = InteractionConfig.SubText;
	InteractionOption.InteractionAbilityToGrant = InteractionConfig.AbilityClass;
	InteractionOption.InteractionWidgetClass = InteractionConfig.WidgetClass;
}


