// Fill out your copyright notice in the Description page of Project Settings.


#include "CrosshairWidget.h"

#include "Components/Image.h"

void UCrosshairWidget::ChangeCrosshairColor(FLinearColor NewColor)
{
	CrosshairImage->SetColorAndOpacity(NewColor);
}
