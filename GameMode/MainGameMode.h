// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MainGameMode.generated.h"

class ATilePoolManager;

/**
 * 
 */
UCLASS()
class PP_API AMainGameMode : public AGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	ATilePoolManager* TilePoolManager;

	UPROPERTY(EditAnywhere, Category="Tile")
	int32 InitialTileCount = 5;    

	UPROPERTY(EditAnywhere, Category="Tile")
	float TileLength = 2500;    
};
