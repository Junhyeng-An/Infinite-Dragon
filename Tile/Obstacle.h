#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Obstacle.generated.h"

class UStaticMeshComponent;

UCLASS()
class PP_API AObstacle : public AActor
{
	GENERATED_BODY()

public:
	AObstacle();

	void ActivateObstacle();
	void DeactivateObstacle();



protected:
	UPROPERTY(EditDefaultsOnly ,Category = "Tile")
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UFUNCTION(BlueprintCallable)
    void ApplyEffectToTarget(AActor* Target, TSubclassOf<UGameplayEffect> Effect, USoundBase* HitSound);
	
	UPROPERTY(EditAnywhere, Category="Effect")
    TSubclassOf<UGameplayEffect> EffectClass;

};
