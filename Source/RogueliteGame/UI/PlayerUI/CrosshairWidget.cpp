

#include "CrosshairWidget.h"
#include "Components/Image.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"

void UCrosshairWidget::ChangeCrosshairColor(FLinearColor NewColor)
{
	CrosshairImage->SetColorAndOpacity(NewColor);
}

void UCrosshairWidget::ChangeCrosshairSprite(UTexture2D* NewSprite,bool bShouldBeStored)
{
	if (bShouldBeStored) 
	{
		if (NewSprite != GetCrosshairSprite("Reload") && NewSprite != GetCrosshairSprite("Default"))
		{
			PreviousCrosshairSprite = CurCrosshairSprite;
		}
	}
	CurCrosshairSprite = NewSprite;
	CrosshairImage->SetBrushFromTexture(CurCrosshairSprite);
	
}

UTexture2D* UCrosshairWidget::ReturnPreviousCrosshairSprite()
{
	return PreviousCrosshairSprite;
}

UTexture2D* UCrosshairWidget::GetCrosshairSprite(FString SpriteName)
{
	return CrosshairSprites[SpriteName];
}

void UCrosshairWidget::SetCrosshairSprite()
{
	CurCrosshairSprite = UCustomGameInstance::GetMainPlayer()->ReturnCurWeapon()->WeaponData->WeaponCursor;
}




