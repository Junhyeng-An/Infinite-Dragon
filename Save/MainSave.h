#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MainSave.generated.h"

UCLASS()
class PP_API UMainSave : public USaveGame
{
    GENERATED_BODY()

public:
    UMainSave();

    UPROPERTY(SaveGame)
    int32 HighScore;

    UPROPERTY(SaveGame)
    float SFX;
    
    UPROPERTY(SaveGame)
    float BGM;
        


    UFUNCTION(Category = "SaveData")
    void AddScore(float NewScore);
    
    UFUNCTION(Category = "SaveData")
    bool SaveGame();

    UFUNCTION(Category = "SaveData")
    int32 GetHighScores() const { return HighScore; }

    UFUNCTION(Category = "SaveData")
    float GetSFX() const { return SFX; }
    UFUNCTION(Category = "SaveData")
    float GetBGM() const { return BGM; }

    UFUNCTION(Category = "SaveData")
    void SetSFX(float Volume);

    UFUNCTION(Category = "SaveData")
    void SetBGM(float Volume);


    
    static const FString SaveSlotName;
    static const int32 UserIndex;
private:
};