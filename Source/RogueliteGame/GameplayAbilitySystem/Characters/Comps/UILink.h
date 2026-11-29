
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "UILink.generated.h"


class UPlayerPauseMenu;
class UCrosshairWidget;
class UPlayerHudUI;
class ULevelUpUI;
//This class is to link UI to the player, all UI connected to the player should be found here 
UCLASS(Blueprintable)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	UUILink();
	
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
	
	UFUNCTION(BlueprintCallable,meta=(AdvancedDisplay = 2))
	void UpdateAmmoUI(bool HasInfReserves, int NewCurAmmo, int NewReserveAmmo);
	
	UFUNCTION(BlueprintCallable)
	void ShowAmmoUI(bool bIsVisible);
	
	UFUNCTION(BlueprintCallable)
	void ShowAmmoCounterText(bool bHide);
	
	UFUNCTION(BlueprintCallable)
	void ShowPauseMenu(bool bHide);
	
	UFUNCTION(BlueprintCallable)
	void UpdateHoveredObjectCount(bool bIsRemoving);

	UFUNCTION(BlueprintCallable)
	void UpdateEquippedHighlight(int EquippedHighlight, bool bIsUnEquipping);
	
	UFUNCTION(BlueprintCallable)
	void SetCrosshairSprite();
	
	UFUNCTION(BlueprintCallable)
	void ChangeCrosshairSprite(UTexture2D* NewSprite, bool bShouldBeStored);
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* ReturnPreviousCrosshairSprite();
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* GetCrosshairSprite(FString SpriteName);
	
	UFUNCTION(BlueprintCallable)
	void UpdateExpBar(float CurExp, float ExpForNextLevel);

	void UpdateHealthBar(float CurHealth, float CurMaxHealth);
	
};
