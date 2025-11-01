// Fill out your copyright notice in the Description page of Project Settings.


#include "MainWidget.h"

void UMainWidget::SetWidgetController(UObject* Controller)
{
	WidgetController = Controller;
	BluePrintWidgetControllerSet();
}

int UMainWidget::Hit_Score(const int32 hit) const
{
	if (hit <= 0)
		return 3.0f;
	else if (hit <= 3)
		return 2.0f;
	else if (hit <= 5)
		return 1.5f;
	else
		return 1.0f;

}
