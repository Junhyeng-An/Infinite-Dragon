#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Tile.generated.h"

class AEffectItemPoolManager;
class UStaticMeshComponent;
class UBoxComponent;
class UArrowComponent;
class AObstaclePoolManager;
class ATilePoolManager;
class AEffectItem;
class AObstacle;

UCLASS()
class PP_API ATile : public AActor
{
    GENERATED_BODY()
public:
    ATile();

    void ActivateTile();            
    void DeactivateTile();          

    void SetPoolManager(ATilePoolManager* InPoolManager);
    void SetObstaclePoolManager(AObstaclePoolManager* InObstaclePoolManager);
    void SetEffectItemPoolManager(AEffectItemPoolManager* InEffectItemPoolManager);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere) TObjectPtr<UStaticMeshComponent> Plane;
    UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent>        SpawnCollider;
    UPROPERTY(EditAnywhere) TObjectPtr<UBoxComponent>        DestroyCollider;
    UPROPERTY(EditAnywhere) TObjectPtr<UArrowComponent>      ForwardComponent;    
    UPROPERTY(EditAnywhere, Category="EffectItem")
    TObjectPtr<UBoxComponent> EffectSpawnVolume;                                   

    UPROPERTY(EditAnywhere, Category="Spawn Frequency", meta=(ClampMin="0", ClampMax="1")) float ObstacleSpawnProbability   = 0.5f;
    UPROPERTY(EditAnywhere, Category="Spawn Frequency", meta=(ClampMin="0", ClampMax="1")) float EffectItemSpawnProbability = 0.5f;

    UPROPERTY() ATilePoolManager*      TilePoolManager     = nullptr;
    UPROPERTY() AObstaclePoolManager*  ObstaclePoolManager = nullptr;
    UPROPERTY() AEffectItemPoolManager* EffectItemPoolManager = nullptr;

    UFUNCTION()
    void HandleSpawnOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
);
    UFUNCTION()
    void HandleDestroyOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );
    void SpawnObstacles();      // Arrow 기준
    void SpawnEffectItems();    // Box 랜덤
};