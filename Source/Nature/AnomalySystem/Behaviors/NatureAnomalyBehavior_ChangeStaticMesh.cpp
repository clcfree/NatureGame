// Copyright Epic Games, Inc. All Rights Reserved.

#include "NatureAnomalyBehavior_ChangeStaticMesh.h"

#include "Components/StaticMeshComponent.h"
#include "GameFramework/Actor.h"
#include "Nature/AnomalySystem/NatureAnomalyComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(NatureAnomalyBehavior_ChangeStaticMesh)

void UNatureAnomalyBehavior_ChangeStaticMesh::OnAnomalyTriggered_Implementation()
{
	UStaticMeshComponent* TargetMeshComponent = ResolveTargetMeshComponent();
	if (!TargetMeshComponent || !AnomalyMesh)
	{
		return;
	}

	// 触发前先保存原 Mesh，停止异常时可以恢复。
	OriginalMesh = TargetMeshComponent->GetStaticMesh();
	TargetMeshComponent->SetStaticMesh(AnomalyMesh);
}

void UNatureAnomalyBehavior_ChangeStaticMesh::OnAnomalyStopped_Implementation()
{
	// 有些异常只负责替换，不需要自动恢复。
	if (!bRestoreOriginalMeshOnStop)
	{
		return;
	}

	// 优先使用触发时缓存的组件；如果缓存失效，再尝试重新解析。
	UStaticMeshComponent* TargetMeshComponent = CachedTargetMeshComponent.Get();
	if (!TargetMeshComponent)
	{
		TargetMeshComponent = ResolveTargetMeshComponent();
	}

	if (TargetMeshComponent)
	{
		TargetMeshComponent->SetStaticMesh(OriginalMesh);
	}
}

UStaticMeshComponent* UNatureAnomalyBehavior_ChangeStaticMesh::ResolveTargetMeshComponent()
{
	// 已解析过的组件直接复用，减少组件遍历开销。
	if (UStaticMeshComponent* CachedComponent = CachedTargetMeshComponent.Get())
	{
		return CachedComponent;
	}

	// 行为通过所属异常组件拿到 Actor，再从 Actor 上查找目标组件。
	const UNatureAnomalyComponent* OwningAnomalyComponent = GetOwningAnomalyComponent();
	AActor* Owner = OwningAnomalyComponent ? OwningAnomalyComponent->GetOwner() : nullptr;
	if (!Owner)
	{
		return nullptr;
	}

	if (!TargetComponentName.IsNone())
	{
		// 指定组件名时，只匹配同名 StaticMeshComponent。
		TArray<UStaticMeshComponent*> MeshComponents;
		Owner->GetComponents<UStaticMeshComponent>(MeshComponents);
		for (UStaticMeshComponent* MeshComponent : MeshComponents)
		{
			if (MeshComponent && MeshComponent->GetFName() == TargetComponentName)
			{
				CachedTargetMeshComponent = MeshComponent;
				return MeshComponent;
			}
		}

		return nullptr;
	}

	// 未指定组件名时，默认使用 Actor 上找到的第一个 StaticMeshComponent。
	UStaticMeshComponent* MeshComponent = Owner->FindComponentByClass<UStaticMeshComponent>();
	CachedTargetMeshComponent = MeshComponent;
	return MeshComponent;
}
