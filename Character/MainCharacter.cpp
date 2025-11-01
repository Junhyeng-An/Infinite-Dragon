// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacter.h"

#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "PP/Controller/MainController.h"
#include "PP/PlayerState/MainPlayerState.h"
#include "PP/UI/HUD/MainHUD.h"

AMainCharacter::AMainCharacter()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(FName("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll= false;
	
	Camera = CreateDefaultSubobject<UCameraComponent>(FName("Camera"));
	Camera -> SetupAttachment(SpringArm);
	SpringArm->CameraLagSpeed = 10.f;  

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(0.f,400.f,0.f);
	GetCharacterMovement()->MaxWalkSpeed = 1000.f;
	GetCharacterMovement()->DisableMovement();
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}
void AMainCharacter::InitActorInfo()
{
	AMainPlayerState* PS = Cast<AMainPlayerState>(GetPlayerState());
	if (PS)
	{
		AbilitySystem = PS->GetAbilitySystemComponent();
		AttributeSet = PS->GetAttributeSet();

		AbilitySystem->InitAbilityActorInfo(PS, this);
	}
	if (AMainController * PC = Cast<AMainController>(GetController()))
	{
		AMainHUD* MainHUD = Cast<AMainHUD>(PC->GetHUD());
		if (MainHUD)
		{
			MainHUD->InitOverlay(PC, PS, AbilitySystem, AttributeSet);
		}
	}
	
}
void AMainCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitActorInfo();
}
void AMainCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitActorInfo();
}
void AMainCharacter::CameraRig(float Deltatime)
{
	if (!Camera) return;
	PlayerController = PlayerController == nullptr ? PlayerController = Cast<AMainController>(GetController()) : PlayerController;

	if (PlayerController == nullptr) return;
	const float  CamTheta =  PlayerController->GetTheta()   + PI;      // Θ + π  (항상 0~2π 사이로 굳이 클램프할 필요 X)

	FVector Center(GetActorLocation().X - 800, 0.f, 0.f);   // 파이프 중심 (축은 X라 가정)
	FVector CamOffset(0.f,
					  100 * FMath::Cos(CamTheta),
					  100 * FMath::Sin(CamTheta));

	FVector TargetLoc = Center + CamOffset;
	Camera->SetWorldLocation(TargetLoc);

	Camera->SetWorldLocation(TargetLoc);

	FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(TargetLoc,
																GetActorLocation());
	Camera->SetWorldRotation(LookAtRot); 

	
}
void AMainCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	CameraRig(DeltaSeconds);
	
}
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();

	HP_Decrease();
	SpeedUp();
}

void AMainCharacter::HP_Decrease()
{
	if (AbilitySystem)
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystem->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystem->MakeOutgoingSpec(HP_Decrease_Effect,1.f,EffectContext);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
	}
}
void AMainCharacter::SpeedUp() const
{
	if (AbilitySystem )
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystem->MakeEffectContext();
		EffectContext.AddSourceObject(this);
		FGameplayEffectSpecHandle EffectSpecHandle = AbilitySystem->MakeOutgoingSpec(SpeedUp_Effect,1.f,EffectContext);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
	}
}

void AMainCharacter::Hit_Montage() const
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && HitReactMontage)
	{
		AnimInstance->Montage_Play(HitReactMontage);
		UGameplayStatics::PlaySoundAtLocation(GetWorld(),HitSound,GetActorLocation());
	}
}

void AMainCharacter::GameOver() const
{

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.0f);


	
	GetMesh()->SetVisibility(false);
	
}
