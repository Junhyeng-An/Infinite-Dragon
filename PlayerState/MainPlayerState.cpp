// Fill out your copyright notice in the Description page of Project Settings.


#include "MainPlayerState.h"

#include "PP/AbilitySystem/MainAbilitySystemComponent.h"
#include "PP/AbilitySystem/MainAttributeSet.h"

AMainPlayerState::AMainPlayerState()
{
	SetNetUpdateFrequency(100.f);

	AbilitySystem = CreateDefaultSubobject<UMainAbilitySystemComponent>(FName("AbilitySystem"));
	AbilitySystem->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	AbilitySystem->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UMainAttributeSet>(FName("AttributeSet"));
}

UAbilitySystemComponent* AMainPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

UAttributeSet* AMainPlayerState::GetAttributeSet() const
{
	return AttributeSet;
}
