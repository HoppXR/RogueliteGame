// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPauseMenu.h"

void UPlayerPauseMenu::ShowPauseMenu(bool bIsVisible)
{
	ESlateVisibility SlateVisibility = ESlateVisibility::Collapsed;
	if (bIsVisible)
	{
		SlateVisibility = ESlateVisibility::Visible;
		
	}
	
	SetVisibility(SlateVisibility);
	
}
