// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "WeaponStatsUI.generated.h"

class UVerticalBox;
class ABaseWeaponComp;
class UStatDisplayUI;
/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UWeaponStatsUI : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	
public:
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	TObjectPtr<UVerticalBox> StatsContainer;
	
	UPROPERTY(BlueprintReadWrite)
	TMap<EPassiveUpgradeType,UStatDisplayUI*> StatDisplays;
	
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void SetUpDisplaySlots();

	UFUNCTION(BlueprintCallable)
	void UpdateDisplaySlots(EPassiveUpgradeType UpgradeType,ABaseWeaponComp* CurWeapon);
	
	UFUNCTION(BlueprintCallable)
	void UpdateAllDisplays(ABaseWeaponComp* CurWeapon);
};
