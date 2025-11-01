// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterBase.h"

ACharacterBase::ACharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;


	
}
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
}

UAbilitySystemComponent* ACharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

UAttributeSet* ACharacterBase::GetAttributeSet() const
{
	return AttributeSet;
}
