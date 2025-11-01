// Fill out your copyright notice in the Description page of Project Settings.


#include "OverlayWidgetController.h"
#include "Kismet/GameplayStatics.h"
#include "PP/AbilitySystem/MainAttributeSet.h"
#include "PP/Character/MainCharacter.h"
#include "PP/Save/MainSave.h"


void UOverlayWidgetController::BroadCastInitialValue()
{
	UMainAttributeSet* AS = Cast<UMainAttributeSet>(AttributeSet);

	OnHealthChange.Broadcast(AS->GetHealth());
	OnMaxHealthChange.Broadcast(AS->GetMaxHealth());
	OnCoinChange.Broadcast(AS->GetCoin());
	OnSpeedChange.Broadcast(AS->GetSpeed());
	OnHitChange.Broadcast(AS->GetHit());

	if (!MainSave)
	{
		LoadGame();
	}
	
}
UOverlayWidgetController::UOverlayWidgetController()
{
	MainSave = Cast<UMainSave>(UGameplayStatics::CreateSaveGameObject(UMainSave::StaticClass()));
	MainSave = nullptr;
}
void UOverlayWidgetController::BindCallBack()
{
	UMainAttributeSet* AS = Cast<UMainAttributeSet>(AttributeSet);

	// Gas Document 4.3.4
	AbilitySystem->GetGameplayAttributeValueChangeDelegate(AS->GetHealthAttribute()).
	AddUObject(this,&UOverlayWidgetController::CallHealthChange);

	AbilitySystem->GetGameplayAttributeValueChangeDelegate(AS->GetMaxHealthAttribute()).
	AddUObject(this,&UOverlayWidgetController::CallMaxHealthChange);

	AbilitySystem->GetGameplayAttributeValueChangeDelegate(AS->GetCoinAttribute()).
	AddUObject(this,&UOverlayWidgetController::CallCoinChange);

	AbilitySystem->GetGameplayAttributeValueChangeDelegate(AS->GetSpeedAttribute()).
	AddUObject(this,&UOverlayWidgetController::CallSpeedChange);

	AbilitySystem->GetGameplayAttributeValueChangeDelegate(AS->GetHitAttribute()).
	AddUObject(this,&UOverlayWidgetController::CallHitChange);
}
void UOverlayWidgetController::CallHealthChange(const FOnAttributeChangeData& Data) // FOnAttributeChangeData !!Must be Const or Error
{
	OnHealthChange.Broadcast(Data.NewValue);
	
	if (Data.NewValue <= 0.f) GameOver();
	
}
void UOverlayWidgetController::CallMaxHealthChange(const FOnAttributeChangeData& Data)
{
	OnMaxHealthChange.Broadcast(Data.NewValue);
}
void UOverlayWidgetController::CallCoinChange(const FOnAttributeChangeData& Data)
{
	OnCoinChange.Broadcast(Data.NewValue);
}
void UOverlayWidgetController::CallSpeedChange(const FOnAttributeChangeData& Data)
{
	OnSpeedChange.Broadcast(Data.NewValue);
}
void UOverlayWidgetController::CallHitChange(const FOnAttributeChangeData& Data)
{
	OnHitChange.Broadcast(Data.NewValue);
}
void UOverlayWidgetController::GameOver()
{
	AMainCharacter* MainCharacter = Cast<AMainCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	MainCharacter->GameOver();
	OnGameOver.Broadcast();
}
void UOverlayWidgetController::SaveScore(int32 Value)
{
	if (!MainSave)
	{
		MainSave = Cast<UMainSave>(UGameplayStatics::CreateSaveGameObject(UMainSave::StaticClass()));
	}
    
	if (MainSave)
	{
		MainSave->AddScore(Value);
		
		HighScore = HighScore > Value ? HighScore : Value;
	}
}
void UOverlayWidgetController::LoadGame()
{
	UMainSave* LoadedGame = Cast<UMainSave>(UGameplayStatics::LoadGameFromSlot(UMainSave::SaveSlotName, UMainSave::UserIndex));
    
	if (LoadedGame)
	{
		MainSave = LoadedGame;
	}
	else
	{
		MainSave = Cast<UMainSave>(UGameplayStatics::CreateSaveGameObject(UMainSave::StaticClass()));
	}

	if (MainSave)
	{
		HighScore = MainSave->GetHighScores();
		BGM = MainSave->GetBGM();
		SFX = MainSave->GetSFX();
	}
	
}

void UOverlayWidgetController::Set_SFX_FUNC(float Volume)
{
	SFX = Volume;
	MainSave->SetSFX(SFX);
	MainSave->SaveGame();
}

void UOverlayWidgetController::Set_BGM_FUNC(float Volume)
{
	BGM = Volume;
	MainSave->SetBGM(BGM);
	MainSave->SaveGame();
}
