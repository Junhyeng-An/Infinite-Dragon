#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EffectItem.generated.h"

class UGameplayEffect;
class UStaticMeshComponent;

UCLASS()
class PP_API AEffectItem : public AActor
{
	GENERATED_BODY()

public:
	AEffectItem();

	void ActivateEffectItem();
	void DeactivateEffectItem();



	
protected:
	UPROPERTY(EditDefaultsOnly ,Category = "Tile")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UFUNCTION(BlueprintCallable)
	void ApplyEffectToTarget(AActor* Target, TSubclassOf<UGameplayEffect> Effect, USoundBase* HitSound);

	UPROPERTY(EditAnywhere, Category="Effect")
	TSubclassOf<UGameplayEffect> EffectClass;

};
