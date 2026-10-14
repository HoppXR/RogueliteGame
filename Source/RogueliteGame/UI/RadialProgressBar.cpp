// Fill out your copyright notice in the Description page of Project Settings.


#include "RadialProgressBar.h"

#include "Components/Image.h"
#include "Materials/MaterialExpressionLandscapeVisibilityMask.h"

void URadialProgressBar::UpdatePercentage(float Percentage)
{
	if (!RadialProgressBar)
	{
		RadialProgressBar = UMaterialInstanceDynamic::Create(BarMaterial, this);
		BarImage->SetBrushFromMaterial(RadialProgressBar);
	}
	RadialProgressBar->SetScalarParameterValue("Percentage", Percentage);
}
