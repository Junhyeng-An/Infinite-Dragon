#include "EffectItemPoolManager.h"
#include "EffectItem.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

AEffectItemPoolManager::AEffectItemPoolManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AEffectItemPoolManager::BeginPlay()
{
    Super::BeginPlay();
    InitializePool();
}

void AEffectItemPoolManager::InitializePool()
{
    if (EffectItemClasses.Num() == 0) return;

    UWorld* World = GetWorld();
    if (!World) return;

    for (TSubclassOf<AEffectItem> ObClass : EffectItemClasses)
    {
        if (!*ObClass) continue;

        for (int32 i = 0; i < PoolSizePerClass; ++i)
        {
            AEffectItem* EffectItem = World->SpawnActor<AEffectItem>(ObClass);
            if (EffectItem)
            {
                EffectItem->DeactivateEffectItem();
                InactivePool.Add(EffectItem);
            }
        }
    }
}

AEffectItem* AEffectItemPoolManager::SpawnFromPool(const FTransform& SpawnTM, AActor* Parent)
{
    if (InactivePool.Num() == 0 || EffectItemClasses.Num() == 0)
        return nullptr;

    int32 RandomClassIndex = FMath::RandRange(0, EffectItemClasses.Num() - 1);
    TSubclassOf<AEffectItem> RandomClass = EffectItemClasses[RandomClassIndex];

    AEffectItem* SelectedEffectItem = nullptr;
    for (int32 i = 0; i < InactivePool.Num(); ++i)
    {
        if (InactivePool[i] && InactivePool[i]->IsA(RandomClass))
        {
            SelectedEffectItem = InactivePool[i];
            InactivePool.RemoveAt(i);
            break;
        }
    }

    if (!SelectedEffectItem)
    {
        SelectedEffectItem = InactivePool.Pop();
    }

    if (!SelectedEffectItem)
        return nullptr;

    SelectedEffectItem->SetActorTransform(SpawnTM);
    SelectedEffectItem->AttachToActor(Parent, FAttachmentTransformRules::KeepWorldTransform);
    SelectedEffectItem->ActivateEffectItem();

    ActiveList.Add(SelectedEffectItem);

    return SelectedEffectItem;
}

void AEffectItemPoolManager::ReturnToPool(AEffectItem* EffectItem)
{
    if (!EffectItem) return;

    EffectItem->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    EffectItem->DeactivateEffectItem();

    ActiveList.Remove(EffectItem);
    InactivePool.Add(EffectItem);
}
