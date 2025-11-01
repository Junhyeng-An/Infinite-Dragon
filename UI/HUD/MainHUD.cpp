// Fill out your copyright notice in the Description page of Project Settings.


#include "MainHUD.h"

#include "Blueprint/UserWidget.h"
#include "PP/UI/Widget/MainWidget.h"
#include "PP/UI/Widget/MainWidgetController.h"
#include "PP/UI/Widget/OverlayWidgetController.h"

UOverlayWidgetController* AMainHUD::GetOverlayWidgetController(APlayerController* PC, APlayerState* PS,
                                                            UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	if (WidgetController == nullptr)
	{
		WidgetController = NewObject<UOverlayWidgetController>(this,WidgetControllerClass);
		WidgetController->SetController(PC,PS,ASC,AS);
	}
	return WidgetController;	
}

void AMainHUD::InitOverlay(APlayerController* PC, APlayerState *PS, UAbilitySystemComponent* ASC , UAttributeSet* AS)
{
	UUserWidget*Widget = CreateWidget<UUserWidget>(GetWorld(),OverlayWidgetClass);

	OverlayWidget = Cast<UMainWidget>(Widget);
	
	UOverlayWidgetController* OverlayController = GetOverlayWidgetController(PC,PS,ASC,AS);

	OverlayWidget->SetWidgetController(OverlayController);
	OverlayController->BroadCastInitialValue();
	OverlayController->BindCallBack();
	
	OverlayWidget->AddToViewport();
}
