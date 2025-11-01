#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MainController.generated.h"

class UMainAttributeSet;
class UAttributeSet;
class IEnemyInterface;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;



UCLASS()
class PP_API AMainController : public APlayerController
{
	GENERATED_BODY()

public:
	AMainController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> OptionAction;


	
	void Move(const FInputActionValue& InputValue);
	void StartJump();
	void SetPosition(float DeltaTime);
	

	UPROPERTY(EditAnywhere, Category = "Movement")
	float Radius = 300.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float AngularSpeed = 2.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float JumpStrength = 550.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float RadialGravity = 980.f;



	FORCEINLINE float GetTheta() const { return Theta; }
	FORCEINLINE float GetRadius() const { return Radius; }
	FORCEINLINE bool GetIsJumping() const { return bIsJumping; }

private:
	float Theta = -PI / 2.f;
	float InputRight = 0.f;
	float JumpVelocity = 0.f;
	bool bIsJumping = false;
	float CurrentRadius = 0.f;

	float StartX = 0.f;
	float TravelX = 0.f;

	UPROPERTY()
	UMainAttributeSet * AS;
	
};
