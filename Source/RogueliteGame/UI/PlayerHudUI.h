// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Components/TextBlock.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "PlayerHudUI.generated.h"

/**
 * 
 */


UCLASS()
class ROGUELITEGAME_API UPlayerHudUI : public UUserWidget
{
	GENERATED_BODY()
	
public: 
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* AmmoCounterText;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UCanvasPanel* WeaponDetailPanel;
	
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void HideAmmoUI(bool bHide);
	
	UFUNCTION(BlueprintCallable)
	void UpdateAmmoCounterText(int NewCurAmmo, int NewReserveAmmo);

};
