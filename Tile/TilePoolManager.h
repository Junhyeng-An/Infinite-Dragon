#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TilePoolManager.generated.h"

class AEffectItemPoolManager;
class ATile;
class AObstaclePoolManager;

UCLASS()
class PP_API ATilePoolManager : public AActor
{
	GENERATED_BODY()
public:
	ATilePoolManager();

	void SpawnFromPool(const FTransform& SpawnTM);

	void ReturnToPool(ATile* Tile);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category="Tile")
	TArray<TSubclassOf<ATile>> TileClassList;

	UPROPERTY(EditAnywhere, Category="Tile")
	int32 PoolSizePerClass = 5;

	UPROPERTY(EditAnywhere, Category="Tile")
	AObstaclePoolManager* ObstaclePoolManager = nullptr;

	UPROPERTY(EditAnywhere, Category="Tile")
	AEffectItemPoolManager* EffectItemPoolManager = nullptr;

	TMap<TSubclassOf<ATile>, TArray<ATile*>> InactivePoolMap;
	UPROPERTY() TArray<ATile*> ActiveTiles;

	void InitializePool();
};
