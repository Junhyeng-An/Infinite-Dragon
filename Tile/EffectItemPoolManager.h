#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EffectItemPoolManager.generated.h"

class AEffectItem;

UCLASS()
class PP_API AEffectItemPoolManager : public AActor
{
	GENERATED_BODY()

public:
	AEffectItemPoolManager();

	AEffectItem* SpawnFromPool(const FTransform& SpawnTM, AActor* Parent);

	void ReturnToPool(AEffectItem* EffectItem);

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Tile")
	TArray<TSubclassOf<AEffectItem>> EffectItemClasses;

	UPROPERTY(EditAnywhere, Category = "Tile")
	int32 PoolSizePerClass = 10;

	UPROPERTY()
	TArray<AEffectItem*> InactivePool;

	UPROPERTY()
	TArray<AEffectItem*> ActiveList;

	void InitializePool();
};
