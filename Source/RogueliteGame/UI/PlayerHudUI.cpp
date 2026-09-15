// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHudUI.h"

	
void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
	
}
