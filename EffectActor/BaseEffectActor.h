// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "GameplayEffect.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseEffectActor.generated.h"



class UGameplayEffect;
class USphereComponent;
UCLASS()
class PP_API ABaseEffectActor : public AActor
{
	GENERATED_BODY()

public:
	ABaseEffectActor();

protected:
	virtual void BeginPlay() override;
	UFUNCTION()
	virtual void BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	virtual void EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
private:
	UPROPERTY(EditAnywhere , Category= "Effect")
   	TSubclassOf<UGameplayEffect> EffectClass;
    void ApplyEffect(AActor* OtherActor, TSubclassOf<UGameplayEffect> Effect);
    UPROPERTY(EditAnywhere, Category="Effect")
    float EffectLevel;


	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USphereComponent> SphereComponent;


	
};
