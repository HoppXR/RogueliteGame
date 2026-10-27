// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RadialProgressBar.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API URadialProgressBar : public UUserWidget
{
	GENERATED_BODY()


public:
	
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintReadWrite)
	UMaterialInstanceDynamic* RadialProgressBar;
	
	UPROPERTY(meta=(BindWidget))
	UImage* BarImage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UMaterialInterface* BarMaterial;
	
	
	UFUNCTION(BlueprintCallable)
	void UpdatePercentage(float Percentage);
};
