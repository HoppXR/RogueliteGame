
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "UILink.generated.h"


class ABaseWeaponComp;
class UPlayerPauseMenu;
class UCrosshairWidget;
class UPlayerHudUI;
class ULevelUpUI;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FShowPauseMenu, bool, bVisible);
DECLARE_MULTICAST_DELEGATE_OneParam(FShowStatsDisplay, bool);
DECLARE_MULTICAST_DELEGATE_TwoParams(FUpdateEquippedHighlight,int,bool);
DECLARE_MULTICAST_DELEGATE_TwoParams(FUpdateExpBar,float,float);
DECLARE_MULTICAST_DELEGATE_TwoParams(FUpdateHealthBar,float,float);
DECLARE_MULTICAST_DELEGATE(FSetUpStatDisplay);
DECLARE_MULTICAST_DELEGATE_OneParam(FUpdateAllDisplays,ABaseWeaponComp* CurWeapon)
DECLARE_MULTICAST_DELEGATE_OneParam(FShowAmmoCounter,bool);
//This class is to link UI to the player, all UI connected to the player should be found here 
UCLASS(Blueprintable,BlueprintType)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	UUILink();
	FShowAmmoCounter ShowAmmoCounterText;
	
	FUpdateHealthBar UpdateHealthBar;

	FSetUpStatDisplay SetUpStatDisplay;
	
	FUpdateAllDisplays UpdateAllDisplays;
	
	FUpdateExpBar UpdateExpBar;
	
	FShowStatsDisplay ShowStatsDisplay;
	
	FUpdateEquippedHighlight UpdateEquippedHighlight;
	
	UPROPERTY(BlueprintCallable)
	FShowPauseMenu ShowPauseMenu;
	
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	int HoveredOverObjectCount; 
	
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	bool bIsBlockingCursorChange;
	
protected:
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	ULevelUpUI* LevelUpUI;

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	UPlayerHudUI* PlayerHudUi;

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)    
	UCrosshairWidget* PlayerCrosshair;
	
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)    
	UPlayerPauseMenu* PlayerPauseMenu;
	
public:

	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void BlockCursorChange(bool bIsBlocking);
	
	UFUNCTION(BlueprintCallable)
	void UpdateHoveredObjectCount(bool bIsRemoving);
	
	UFUNCTION(BlueprintCallable)
	void SetCrosshairSprite();
	
	UFUNCTION(BlueprintCallable)
	void ChangeCrosshairSprite(UTexture2D* NewSprite, bool bShouldBeStored);
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* ReturnPreviousCrosshairSprite();
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* GetCrosshairSprite(FString SpriteName);
	
	UFUNCTION(BlueprintCallable)
	ULevelUpUI* ReturnLevelUpUI();
	
	UFUNCTION(BlueprintCallable)
	UPlayerHudUI* ReturnPlayerHudUi();
	
	UFUNCTION(BlueprintCallable)
	UCrosshairWidget* ReturnCrosshairWidget();
	
	UFUNCTION(BlueprintCallable)
	UPlayerPauseMenu* ReturnPlayerPauseMenu();
};
