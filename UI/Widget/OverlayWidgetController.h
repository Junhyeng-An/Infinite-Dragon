// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainWidgetController.h"
#include "OverlayWidgetController.generated.h"

class UGameplayStatics;
class UMainSave;
struct FOnAttributeChangeData;
// BluePrint
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameOver);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChange,float, NewHealth); 
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxHealthChange,float, NewMaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCoinChange,float, NewCoin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpeedChange,float, NewSpeed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitChange,float, NewHit);


/**
 * 
 */
UCLASS(BlueprintType,Blueprintable) // Progress Bar Hp, Mana
class PP_API UOverlayWidgetController : public UMainWidgetController
{
	GENERATED_BODY()
protected:

	
public:
	void BroadCastInitialValue();
	void BindCallBack();

	UOverlayWidgetController();
	
	UPROPERTY(BlueprintAssignable)
	FOnHealthChange OnHealthChange;
	void CallHealthChange(const FOnAttributeChangeData& Data );
	
	UPROPERTY(BlueprintAssignable)
	FOnMaxHealthChange OnMaxHealthChange;
	void CallMaxHealthChange(const FOnAttributeChangeData& Data );

	UPROPERTY(BlueprintAssignable)
	FOnCoinChange OnCoinChange;
	void CallCoinChange(const FOnAttributeChangeData& Data );

	UPROPERTY(BlueprintAssignable)
	FOnSpeedChange OnSpeedChange;
	void CallSpeedChange(const FOnAttributeChangeData& Data );

	UPROPERTY(BlueprintAssignable)
	FOnHitChange OnHitChange;
	void CallHitChange(const FOnAttributeChangeData& Data );


	
	UPROPERTY(BlueprintAssignable)
	FOnGameOver OnGameOver;
	
	void GameOver();


	UPROPERTY()
	UMainSave *MainSave;

	

	UFUNCTION(BlueprintCallable)
	void SaveScore(int32 Value);
	void LoadGame();

	UFUNCTION(BlueprintCallable)
	void Set_SFX_FUNC(float Volume);
	UFUNCTION(BlueprintCallable)
	void Set_BGM_FUNC(float Volume);


	UFUNCTION(BlueprintCallable)
	float GetSFX() const {return SFX;}

	UFUNCTION(BlueprintCallable)
	float GetBGM() const {return BGM;}
	
	UPROPERTY(BlueprintReadOnly)
	int32 HighScore;
	UPROPERTY(BlueprintReadWrite)
	float BGM;
	UPROPERTY(BlueprintReadWrite)
	float SFX;
};
