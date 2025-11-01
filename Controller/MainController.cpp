#include "MainController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PP/AbilitySystem/MainAttributeSet.h"
#include "PP/Character/MainCharacter.h"

AMainController::AMainController()
{
	bReplicates = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

void AMainController::BeginPlay()
{
	Super::BeginPlay();

	check(MappingContext)

	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (Subsystem)
	{
		Subsystem->AddMappingContext(MappingContext, 0);
	}

	APawn* MyPawn = GetPawn();
	if (MyPawn)
	{
		FVector StartPos(-1730, Radius * FMath::Cos(Theta), Radius * FMath::Sin(Theta));
		MyPawn->SetActorLocation(StartPos);
		MyPawn->SetActorRotation(FRotator::ZeroRotator);

		CurrentRadius = Radius;
		StartX = StartPos.X;
		TravelX = 0.f;

		// MovementComponent 비활성화 (떨림 방지용)
		if (ACharacter* Char = Cast<ACharacter>(MyPawn))
		{
			Char->GetCharacterMovement()->DisableMovement(); // 또는 SetMovementMode(MOVE_None);
		}
	}

	SetInputMode(FInputModeGameAndUI());
	SetShowMouseCursor(false);
}

void AMainController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);

	if (EnhancedInput)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ThisClass::StartJump);
	}
}

void AMainController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetPosition(DeltaTime);
}

void AMainController::Move(const FInputActionValue& InputValue)
{
	const FVector2D InputVector = InputValue.Get<FVector2D>();
	InputRight = InputVector.X;
}

void AMainController::StartJump()
{
	if (!bIsJumping)
	{
		bIsJumping = true;
		JumpVelocity = -JumpStrength;
	}
}


void AMainController::SetPosition(float DeltaTime)
{
	Theta += InputRight * AngularSpeed * DeltaTime;

	if (bIsJumping)
	{
		CurrentRadius += JumpVelocity * DeltaTime;
		JumpVelocity += RadialGravity * DeltaTime;

		if (JumpVelocity >= 0 && CurrentRadius >= Radius)
		{
			CurrentRadius = Radius;
			JumpVelocity = 0.f;
			bIsJumping = false;
		}
	}
	else
	{
		CurrentRadius = Radius;
	}

	// 이동
	const float SafeRadius = CurrentRadius - 5.f; // 5cm 여유

	AS = AS== nullptr ? Cast<UMainAttributeSet>(GetPawn<AMainCharacter>()->GetAttributeSet()) : AS;

	if (AS == nullptr) return;
	
	TravelX +=  AS->GetSpeed()* DeltaTime;
	const float X = StartX + TravelX;

	const FVector LocalPos(0, SafeRadius * FMath::Cos(Theta), SafeRadius * FMath::Sin(Theta));
	const FVector WorldPos(X, LocalPos.Y, LocalPos.Z);

	const FVector Tangent = FVector::ForwardVector;
	const FVector Normal = -LocalPos.GetSafeNormal();
	const FRotator NewRot = FRotationMatrix::MakeFromXZ(Tangent, Normal).Rotator();

	if (APawn* MyPawn = GetPawn())
	{
		MyPawn->SetActorLocationAndRotation(WorldPos, NewRot, false, nullptr, ETeleportType::None);
	}
}


