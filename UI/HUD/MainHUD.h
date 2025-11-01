// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MainHUD.generated.h"

class UAbilitySystemComponent;
class UMainWidget;
class UMainWidgetController;
class UAttributeSet;
class UOverlayWidgetController;
/**
 * 
 */
UCLASS()
class PP_API AMainHUD : public AHUD
{
	GENERATED_BODY()


public:
	UOverlayWidgetController* GetOverlayWidgetController(APlayerController* PC, APlayerState *PS, UAbilitySystemComponent* ASC , UAttributeSet* AS);
	void InitOverlay(APlayerController* PC, APlayerState *PS, UAbilitySystemComponent* ASC , UAttributeSet* AS);
	

private:


	UPROPERTY()
	TObjectPtr <UMainWidget> OverlayWidget;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UMainWidget> OverlayWidgetClass;

	UPROPERTY()
	TObjectPtr<UOverlayWidgetController> WidgetController;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UOverlayWidgetController> WidgetControllerClass;
};
