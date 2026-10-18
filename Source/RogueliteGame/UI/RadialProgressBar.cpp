

#include "RadialProgressBar.h"

#include "Components/Image.h"

void URadialProgressBar::UpdatePercentage(float Percentage)
{
	if (!RadialProgressBar)
	{
		RadialProgressBar = UMaterialInstanceDynamic::Create(BarMaterial, this);
		BarImage->SetBrushFromMaterial(RadialProgressBar);
	}
	RadialProgressBar->SetScalarParameterValue("Percentage", Percentage);
}
