#include "TilePoolManager.h"
#include "Tile.h"
#include "Engine/World.h"

ATilePoolManager::ATilePoolManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATilePoolManager::BeginPlay()
{
	Super::BeginPlay();
	InitializePool();
}

void ATilePoolManager::InitializePool()
{
	for (TSubclassOf<ATile> TileClass : TileClassList)
	{
		if (!TileClass) continue;

		for (int32 i = 0; i < PoolSizePerClass; ++i)
		{
			ATile* Tile = GetWorld()->SpawnActor<ATile>(TileClass);
			if (!Tile) continue;

			Tile->SetPoolManager(this);
			Tile->SetObstaclePoolManager(ObstaclePoolManager);
			Tile->SetEffectItemPoolManager(EffectItemPoolManager);
			Tile->DeactivateTile();

			InactivePoolMap.FindOrAdd(TileClass).Add(Tile);
		}
	}
}

void ATilePoolManager::SpawnFromPool(const FTransform& SpawnTM)
{
	if (TileClassList.Num() == 0) return;

	int32 RandomIndex = FMath::RandRange(0, TileClassList.Num() - 1);
	TSubclassOf<ATile> ChosenClass = TileClassList[RandomIndex];

	TArray<ATile*>& Pool = InactivePoolMap.FindOrAdd(ChosenClass);
	if (Pool.Num() == 0) return;

	ATile* Tile = Pool.Pop();
	Tile->SetActorTransform(SpawnTM);
	Tile->ActivateTile();
	ActiveTiles.Add(Tile);
}

void ATilePoolManager::ReturnToPool(ATile* Tile)
{
	if (!Tile) return;

	Tile->DeactivateTile();
	ActiveTiles.Remove(Tile);

	TSubclassOf<ATile> TileClass = Tile->GetClass();
	InactivePoolMap.FindOrAdd(TileClass).Add(Tile);
}
