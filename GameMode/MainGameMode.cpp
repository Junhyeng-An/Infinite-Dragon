// Fill out your copyright notice in the Description page of Project Settings.


// EndlessRunnerGameMode.cpp
#include "MainGameMode.h"
#include "EngineUtils.h"    // TActorIterator
#include "PP/Tile/TilePoolManager.h"

void AMainGameMode::BeginPlay()
{
	Super::BeginPlay();

	for (TActorIterator<ATilePoolManager> It(GetWorld()); It; ++It)
	{
		TilePoolManager = *It;
		break;
	}
	if (!TilePoolManager) { UE_LOG(LogTemp, Error, TEXT("TilePoolManager not found!")); return; }

	const FVector StartLocation = FVector::ZeroVector; 
	for (int32 i = 0; i < InitialTileCount; ++i)
	{
		FTransform TileTM;
		TileTM.SetLocation(StartLocation + FVector(i * TileLength, 0.f, 0.f));
		TilePoolManager->SpawnFromPool(TileTM);
	}

}
