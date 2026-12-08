
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "StatDisplayUI.generated.h"

class ABaseWeaponComp;
class UImage;
class UTextBlock;
/**
 * 
 */
UCLASS(BlueprintType)
class ROGUELITEGAME_API UStatDisplayUI : public UUserWidget
{
	GENERATED_BODY()

protected:
	void NativeConstruct() override;

public:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UImage* StatsContainer;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UTextBlock* StatNameText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UTextBlock* StatValueText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UTextBlock* DescriptionText;
	
	
	UFUNCTION(BlueprintCallable)
	void UpdateStatDisplay(EPassiveUpgradeType UpgradeType,ABaseWeaponComp* CurWeapon);
	
	
	
};
