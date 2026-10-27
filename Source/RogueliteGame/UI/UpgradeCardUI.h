// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UpgradeCardUI.generated.h"

struct FWeaponUpgradeDataValues;
class UTextBlock;
/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UUpgradeCardUI : public UUserWidget
{
	GENERATED_BODY()
	
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ModiferTypeValueText;
	
	UFUNCTION(BlueprintCallable)
	void UpdateModiferValueText(FWeaponUpgradeDataValues UpgradeData);
};
