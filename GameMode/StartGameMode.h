// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StartGameMode.generated.h"

class UMainSave;
/**
 * 
 */
UCLASS()
class PP_API AStartGameMode : public AGameModeBase
{
	GENERATED_BODY()

	AStartGameMode();


	
	UPROPERTY()
	UMainSave *MainSave;

	

	void LoadGame();
public:
	
	UFUNCTION(BlueprintCallable)
	void Set_SFX_FUNC(float Volume);
	UFUNCTION(BlueprintCallable)
	void Set_BGM_FUNC(float Volume);

	UFUNCTION(BlueprintCallable)
	float GetSFX() const {return SFX;}
	UFUNCTION(BlueprintCallable)
	float GetBGM() const {return BGM;}
	UPROPERTY(BlueprintReadWrite)
	float BGM;
	UPROPERTY(BlueprintReadWrite)
	float SFX;

	UFUNCTION(BlueprintCallable)
	void SaveScore();	
	
};

