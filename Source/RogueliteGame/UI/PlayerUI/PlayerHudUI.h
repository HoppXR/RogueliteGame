
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHudUI.generated.h"

/**
 * 
 */


class UWeaponStatsUI;
class UPlayerPauseMenu;
class ULevelUpUI;
class UProgressBar;
class UTextBlock;
class UCanvasPanel;
class UImage;
class ABaseWeaponComp;

UCLASS()
class ROGUELITEGAME_API UPlayerHudUI : public UUserWidget
{
	GENERATED_BODY()
	
public: 

	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UCanvasPanel* WeaponDetailPanel;
	
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	UImage* SelectionBlock_1;
	
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	UImage* SelectionBlock_2;
	
	UPROPERTY(BlueprintReadOnly,meta = (BindWidgetOptional))
	UImage* SelectionBlock_3;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<UImage*> SelectionBlocks;
	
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
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidgetOptional))
	UTextBlock* HealthNumber; 
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UProgressBar* HealthBar;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	ULevelUpUI* LevelUpUI;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UPlayerPauseMenu* PauseMenu;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UWeaponStatsUI* WeaponStatsUI;
	
	
	virtual void NativeConstruct() override;
	
	
	
	UFUNCTION(BlueprintCallable, meta=(AdvancedDisplay = 2))
	void UpdateAmmoCounterText(bool bHasInfReserves, int NewCurAmmo, int NewReserveAmmo);

	
	
	UFUNCTION(BlueprintCallable)
	void UpdateEquippedWeaponHighlight(int EquippedWeapon, bool bIsUnEquipping);
	
	void ShowAmmoCounterText(bool bIsVisible);

	UFUNCTION(BlueprintCallable)
	void UpdateExpBar(float CurExp, float ExpForNextLevel);
	
	UFUNCTION(BlueprintCallable)
	void UpdateHealthBar(float CurHealth,float CurMaxHealth);

	UFUNCTION(BlueprintCallable)
	void ShowStatsDisplay(bool bIsVisible);
	
	UFUNCTION(BlueprintCallable)
	void UpdateAllDisplays(ABaseWeaponComp* CurWeapon);
};
