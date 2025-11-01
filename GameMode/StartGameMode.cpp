// Fill out your copyright notice in the Description page of Project Settings.


#include "StartGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "PP/Save/MainSave.h"

AStartGameMode::AStartGameMode()
{
	LoadGame();
}


void AStartGameMode::LoadGame()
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
		BGM = MainSave->GetBGM();
		SFX = MainSave->GetSFX();
	}
}

void AStartGameMode::Set_SFX_FUNC(float Volume)
{
	SFX = Volume;
	if(!MainSave) return;
	MainSave->SetSFX(SFX);
}

void AStartGameMode::Set_BGM_FUNC(float Volume)
{
	BGM = Volume;
	if(!MainSave) return;
	MainSave->SetBGM(BGM);
}

void AStartGameMode::SaveScore()
{
	if (!MainSave)
	{
	MainSave = Cast<UMainSave>(UGameplayStatics::CreateSaveGameObject(UMainSave::StaticClass()));
    }
	else if (MainSave)
	{
		MainSave->AddScore(0);
	}
}
