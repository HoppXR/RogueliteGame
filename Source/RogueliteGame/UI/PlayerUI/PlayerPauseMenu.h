// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerPauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UPlayerPauseMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	void ShowPauseMenu(bool bHide);
};
