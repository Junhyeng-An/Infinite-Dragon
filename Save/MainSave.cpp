#include "MainSave.h"
#include "Kismet/GameplayStatics.h"

const FString UMainSave::SaveSlotName = FString("HighScores");
const int32 UMainSave::UserIndex = 0;

UMainSave::UMainSave()
{
    HighScore = 0;
    SFX = 1.0f;  
    BGM = 1.0f;  
}

void UMainSave::AddScore(float NewScore)
{
    int32 IntScore = FMath::RoundToInt(NewScore);
    
    if (HighScore < IntScore)
    {
        HighScore = IntScore;
        UE_LOG(LogTemp, Warning, TEXT("New High Score: %d"), HighScore);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Score: %d, Current High Score: %d"), IntScore, HighScore);
    }
    
    SaveGame();


}



bool UMainSave::SaveGame()
{
    return UGameplayStatics::SaveGameToSlot(this, SaveSlotName, UserIndex);
}

void UMainSave::SetSFX(float Volume)
{
    SFX = Volume;
}

void UMainSave::SetBGM(float Volume)
{
    BGM = Volume;
}
