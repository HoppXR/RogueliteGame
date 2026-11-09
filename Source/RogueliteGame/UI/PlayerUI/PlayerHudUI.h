
#pragma once
#include "Components/TextBlock.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/ProgressBar.h"
#include "PlayerHudUI.generated.h"

/**
 * 
 */


class ABaseWeaponComp;

UCLASS()
class ROGUELITEGAME_API UPlayerHudUI : public UUserWidget
{
	GENERATED_BODY()
	
public: 

	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UCanvasPanel* WeaponDetailPanel;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UTextBlock* NameBlock1;
	
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	UTextBlock* NameBlock2;
	
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	UTextBlock* NameBlock3;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<UTextBlock*> NameBlocks;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UTextBlock* CurAmmoText;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UTextBlock* ReserveAmmoText;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UTextBlock* ExpProgressText;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UTextBlock* PlayerLevelText; 
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UProgressBar* ExpBar;
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void ShowAmmoUI(bool bIsVisible);
	
	UFUNCTION(BlueprintCallable, meta=(AdvancedDisplay = 2))
	void UpdateAmmoCounterText(bool bHasInfReserves, int NewCurAmmo, int NewReserveAmmo);

	
	
	UFUNCTION(BlueprintCallable)
	void UpdateEquippedWeaponHighlight(int EquippedWeapon, bool bIsUnEquipping);
	
	UFUNCTION(BlueprintCallable)
	void ShowAmmoCounterText(bool bIsVisible);
	
	UFUNCTION(BlueprintCallable)
	void UpdateExpBar(float CurExp, float ExpForNextLevel);
};
