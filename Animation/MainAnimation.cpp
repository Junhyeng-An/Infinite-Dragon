	// Fill out your copyright notice in the Description page of Project Settings.


#include "MainAnimation.h"
#include "PP/Character/MainCharacter.h"
#include "PP/Controller/MainController.h"

void UMainAnimation::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	MainCharacter = Cast<AMainCharacter>(TryGetPawnOwner());
}

void UMainAnimation::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (MainCharacter == nullptr)
	MainCharacter = Cast<AMainCharacter>(TryGetPawnOwner());

	if (MainCharacter)
	{
		MainController = Cast<AMainController>(MainCharacter->GetController());

		if (MainController)
		bIsJumping  =  MainController->GetIsJumping();
	}

	
}
