// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHudUI.generated.h"

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateAmmoDelegate,int,NewCurAmmo,int,NewMaxAmmo);
UCLASS()
class ROGUELITEGAME_API UPlayerHudUI : public UUserWidget
{
	GENERATED_BODY()
	
public: 
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateAmmoDelegate UpdateAmmo;
};
