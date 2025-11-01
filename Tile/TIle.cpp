#include "Tile.h"
#include "TilePoolManager.h"
#include "ObstaclePoolManager.h"
#include "EffectItemPoolManager.h"
#include "Obstacle.h"
#include "EffectItem.h"

#include "Kismet/KismetMathLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"

ATile::ATile()
{
    PrimaryActorTick.bCanEverTick = false;

    Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
    SetRootComponent(Plane);

    SpawnCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnCollider"));
    SpawnCollider->SetupAttachment(RootComponent);
    SpawnCollider->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    DestroyCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("DestroyCollider"));
    DestroyCollider->SetupAttachment(RootComponent);
    DestroyCollider->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    ForwardComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("Forward"));
    ForwardComponent->SetupAttachment(RootComponent);

    // EffectItem 랜덤 볼륨
    EffectSpawnVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("EffectSpawnVolume"));
    EffectSpawnVolume->SetupAttachment(RootComponent);
    EffectSpawnVolume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ATile::BeginPlay()
{
    Super::BeginPlay();

    SpawnCollider  ->OnComponentBeginOverlap.AddDynamic(this, &ATile::HandleSpawnOverlap);
    DestroyCollider->OnComponentBeginOverlap.AddDynamic(this, &ATile::HandleDestroyOverlap);
}

void ATile::SetPoolManager(ATilePoolManager* InPoolManager)                     { TilePoolManager      = InPoolManager; }
void ATile::SetObstaclePoolManager(AObstaclePoolManager* InObstaclePM)          { ObstaclePoolManager  = InObstaclePM; }
void ATile::SetEffectItemPoolManager(AEffectItemPoolManager* InEffectItemPM)    { EffectItemPoolManager= InEffectItemPM; }

void ATile::ActivateTile()
{
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    SpawnCollider->SetGenerateOverlapEvents(true);

    SpawnObstacles();
    SpawnEffectItems();
}

void ATile::DeactivateTile()
{
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);

    // 자식 Obstacle & EffectItem 반환
    TArray<AActor*> Attached;
    GetAttachedActors(Attached);
    for (AActor* Child : Attached)
    {
        if (AObstacle* Obs = Cast<AObstacle>(Child))
        {
            if (ObstaclePoolManager)
                ObstaclePoolManager->ReturnToPool(Obs);
        }
        else if (AEffectItem* Item = Cast<AEffectItem>(Child))
        {
            if (EffectItemPoolManager)
                EffectItemPoolManager->ReturnToPool(Item);
        }
    }
}

void ATile::HandleSpawnOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    if (!TilePoolManager) return;

    FTransform NextTM = ForwardComponent->GetComponentTransform();
    TilePoolManager->SpawnFromPool(NextTM);
    SpawnCollider->SetGenerateOverlapEvents(false);
}


void ATile::HandleDestroyOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    if (TilePoolManager)
        TilePoolManager->ReturnToPool(this);
}


// 중요 ! 
//  Tag를 통해 아이템 생성을 조절 

void ATile::SpawnObstacles()
{
    if (!ObstaclePoolManager) return;

    static const FName ObsTag(TEXT("ObsPoint"));     

    TArray<USceneComponent*> Components;
    GetComponents<USceneComponent>(Components);

    for (USceneComponent* Comp : Components)
    {
        if (!Comp->ComponentHasTag(ObsTag))              continue;
        if (FMath::FRand() > ObstacleSpawnProbability)  continue;

        FTransform SpawnTM = Comp->GetComponentTransform();
        ObstaclePoolManager->SpawnFromPool(SpawnTM, this);
    }
}

void ATile::SpawnEffectItems()
{
 if (!EffectItemPoolManager) return;

    static const FName ObsTag(TEXT("EffectPoint"));     // 에디터 Tag

    TArray<USceneComponent*> Components;
    GetComponents<USceneComponent>(Components);

    for (USceneComponent* Comp : Components)
    {
        if (!Comp->ComponentHasTag(ObsTag))              continue;
        if (FMath::FRand() > EffectItemSpawnProbability)  continue;

        FTransform SpawnTM = Comp->GetComponentTransform();
        EffectItemPoolManager->SpawnFromPool(SpawnTM, this);
    }
}

