// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CrosshairWidget.generated.h"

class URadialProgressBar;
class UImage;
/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UCrosshairWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<FString,UTexture2D*> CrosshairSprites;

	UPROPERTY(BlueprintReadWrite)
	UTexture2D* PreviousCrosshairSprite;
	
	UPROPERTY(BlueprintReadWrite)
	UTexture2D* CurCrosshairSprite;
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UImage* CrosshairImage;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	URadialProgressBar* RadialProgressBar;
	
	UFUNCTION(BlueprintCallable)
	void ChangeCrosshairColor(FLinearColor NewColor);
	
	UFUNCTION(BlueprintCallable)
	void ChangeCrosshairSprite(UTexture2D* NewSprite, bool bShouldBeStored);
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* ReturnPreviousCrosshairSprite();
	
	UFUNCTION(BlueprintCallable)
	UTexture2D* GetCrosshairSprite(FString SpriteName);
	void SetCrosshairSprite();
};
