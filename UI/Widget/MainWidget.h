// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainWidget.generated.h"



/**
 * 
 */
UCLASS()
class PP_API UMainWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* Controller);

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;


protected:
	UFUNCTION(BlueprintImplementableEvent)
	void BluePrintWidgetControllerSet();
	
	UFUNCTION(BlueprintCallable , Category= "Game Over Widget")
	int Hit_Score(const int32 hit)const;
	
	
	
};
