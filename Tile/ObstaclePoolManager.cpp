#include "ObstaclePoolManager.h"
#include "Obstacle.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

AObstaclePoolManager::AObstaclePoolManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AObstaclePoolManager::BeginPlay()
{
    Super::BeginPlay();
    InitializePool();
}

void AObstaclePoolManager::InitializePool()
{
    if (ObstacleClasses.Num() == 0) return;

    UWorld* World = GetWorld();
    if (!World) return;

    for (TSubclassOf<AObstacle> ObClass : ObstacleClasses)
    {
        if (!*ObClass) continue;

        for (int32 i = 0; i < PoolSizePerClass; ++i)
        {
            AObstacle* Obstacle = World->SpawnActor<AObstacle>(ObClass);
            if (Obstacle)
            {
                Obstacle->DeactivateObstacle();
                InactivePool.Add(Obstacle);
            }
        }
    }
}

AObstacle* AObstaclePoolManager::SpawnFromPool(const FTransform& SpawnTM, AActor* Parent)
{
    if (InactivePool.Num() == 0 || ObstacleClasses.Num() == 0)
        return nullptr;

    int32 RandomClassIndex = FMath::RandRange(0, ObstacleClasses.Num() - 1);
    TSubclassOf<AObstacle> RandomClass = ObstacleClasses[RandomClassIndex];

    AObstacle* SelectedObstacle = nullptr;
    for (int32 i = 0; i < InactivePool.Num(); ++i)
    {
        if (InactivePool[i] && InactivePool[i]->IsA(RandomClass))
        {
            SelectedObstacle = InactivePool[i];
            InactivePool.RemoveAt(i);
            break;
        }
    }

    if (!SelectedObstacle)
    {
        SelectedObstacle = InactivePool.Pop();
    }

    if (!SelectedObstacle)
        return nullptr;

    SelectedObstacle->SetActorTransform(SpawnTM);
    SelectedObstacle->AttachToActor(Parent, FAttachmentTransformRules::KeepWorldTransform);
    SelectedObstacle->ActivateObstacle();

    ActiveList.Add(SelectedObstacle);

    return SelectedObstacle;
}

void AObstaclePoolManager::ReturnToPool(AObstacle* Obstacle)
{
    if (!Obstacle) return;

    Obstacle->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    Obstacle->DeactivateObstacle();

    ActiveList.Remove(Obstacle);
    InactivePool.Add(Obstacle);
}
