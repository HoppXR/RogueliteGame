// Fill out your copyright notice in the Description page of Project Settings.


#include "CrosshairWidget.h"

#include "Components/Image.h"

void UCrosshairWidget::ChangeCrosshairColor(FLinearColor NewColor)
{
	CrosshairImage->SetColorAndOpacity(NewColor);
}

void UCrosshairWidget::ChangeCrosshairSprite(UTexture2D* NewSprite)
{
	PreviousSprite = Cast<UTexture2D>(CrosshairImage->GetBrush().GetResourceObject());
	
	CrosshairImage->SetBrushFromTexture(NewSprite);
	
}

UTexture2D* UCrosshairWidget::ReturnPreviousCrosshairSprite()
{
	return PreviousSprite;
}

UTexture2D* UCrosshairWidget::GetCrosshairSprite(FString SpriteName)
{
	return CrosshairSprites[SpriteName];
}




