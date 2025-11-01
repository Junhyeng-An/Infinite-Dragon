#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObstaclePoolManager.generated.h"

class AObstacle;

UCLASS()
class PP_API AObstaclePoolManager : public AActor
{
	GENERATED_BODY()

public:
	AObstaclePoolManager();

	AObstacle* SpawnFromPool(const FTransform& SpawnTM, AActor* Parent);

	void ReturnToPool(AObstacle* Obstacle);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Tile")
	TArray<TSubclassOf<AObstacle>> ObstacleClasses;

	UPROPERTY(EditAnywhere, Category = "Tile")
	int32 PoolSizePerClass = 10;

	UPROPERTY()
	TArray<AObstacle*> InactivePool;

	UPROPERTY()
	TArray<AObstacle*> ActiveList;

	void InitializePool();
};
