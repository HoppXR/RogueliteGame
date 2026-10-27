

#include "RadialProgressBar.h"

#include "Components/Image.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


void URadialProgressBar::NativeConstruct()
{
	Super::NativeConstruct();
	UCustomGameInstance::GetMainPlayer()->UpdateReloadUI.AddUniqueDynamic(this, &URadialProgressBar::UpdatePercentage);
}


void URadialProgressBar::UpdatePercentage(float Percentage)
{
	if (!RadialProgressBar)
	{
		RadialProgressBar = UMaterialInstanceDynamic::Create(BarMaterial, this);
		BarImage->SetBrushFromMaterial(RadialProgressBar);
	}
	RadialProgressBar->SetScalarParameterValue("Percentage", Percentage);
}
