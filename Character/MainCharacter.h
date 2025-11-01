// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "MainCharacter.generated.h"

class UGameplayEffect;
class AMainController;
class UCameraComponent;
class USpringArmComponent;
/**
 * 
 */
UCLASS()
class PP_API AMainCharacter : public ACharacterBase
{
	GENERATED_BODY()
public:
	AMainCharacter();
	void Hit_Montage() const;
	UPROPERTY(EditAnywhere, Category= "AnimMontage")
	UAnimMontage* HitReactMontage;

	void GameOver() const;

	UPROPERTY(EditAnywhere , Category= "Sound")
	USoundBase* HitSound;	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* SpringArm;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;	
	void CameraRig(float Deltatime);

	float StartSpeed = 100.f;	
	

	UPROPERTY()
	class AMainController * PlayerController;

	UPROPERTY(EditAnywhere, Category= "HP_Decrease")
	TSubclassOf<UGameplayEffect> HP_Decrease_Effect;
	void HP_Decrease();

	UPROPERTY(EditAnywhere, Category= "SpeedUp")
	TSubclassOf<UGameplayEffect> SpeedUp_Effect;
	void SpeedUp() const;

	
  	
protected:
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void Tick(float DeltaSeconds) override;
	void InitActorInfo();
	virtual void BeginPlay() override;

	

};
