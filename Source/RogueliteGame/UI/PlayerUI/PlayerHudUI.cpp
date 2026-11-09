

#include "PlayerHudUI.h"

#include "RogueliteGame/Game/CustomGameInstance.h"


void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	if (WeaponDetailPanel)
	{
		WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
	}
	NameBlocks = {NameBlock1, NameBlock2, NameBlock3};

	
	
}


void UPlayerHudUI::ShowAmmoUI(bool bIsVisible)
{
	//Note making custom subclass would allow this, and Show ammo counter text to be merged 
	ESlateVisibility bIsHidden = ESlateVisibility::Collapsed;

	if (bIsVisible)
	{
		bIsHidden = ESlateVisibility::Visible;
	}
	WeaponDetailPanel -> SetVisibility(bIsHidden);
}
	
void UPlayerHudUI::UpdateAmmoCounterText(bool bHasInfReserves,int NewCurAmmo, int NewReserveAmmo)
{
	if (!CurAmmoText || !ReserveAmmoText)
	{
		return;
	}
	if (!bHasInfReserves)
	{
		
		CurAmmoText->SetText(FText::AsNumber(NewCurAmmo));
		ReserveAmmoText->SetText(FText::AsNumber(NewReserveAmmo));
	}
	else
	{
		CurAmmoText->SetText(FText::AsNumber(NewCurAmmo));
		ReserveAmmoText -> SetText(FText::FromString(TEXT("∞")));
	}
}

void UPlayerHudUI::UpdateEquippedWeaponHighlight(int EquippedWeapon, bool bIsUnEquipping)
{
	if (NameBlocks[EquippedWeapon])
	{
		FSlateFontInfo FontInfo = NameBlocks[EquippedWeapon]->GetFont();
	
		FontInfo.OutlineSettings.OutlineColor = FColor::Blue;
		FontInfo.OutlineSettings.OutlineSize = 2 ;
		if (bIsUnEquipping)
		{
			FontInfo.OutlineSettings.OutlineColor = FColor::Black;
			FontInfo.OutlineSettings.OutlineSize = 1;
		}
		NameBlocks[EquippedWeapon]-> SetFont(FontInfo);
	}
	
}

void UPlayerHudUI::ShowAmmoCounterText(bool bIsVisible)
{
	ESlateVisibility bIsHidden = ESlateVisibility::Collapsed;
	if (bIsVisible)
	{
		bIsHidden = ESlateVisibility::Visible;
	}
	if (!CurAmmoText || !ReserveAmmoText ) return;
	CurAmmoText->SetVisibility(bIsHidden);
	ReserveAmmoText->SetVisibility(bIsHidden);
}

void UPlayerHudUI::UpdateExpBar(float CurExp, float ExpForNextLevel)
{
	if (UCustomGameInstance::GetMainPlayer() == nullptr) return;
	if (UCustomGameInstance::GetMainPlayer()->WeaponsManager == nullptr) return;
	if (UCustomGameInstance::GetMainPlayer()->WeaponsManager->CurWeapon == nullptr) return;
	float CurPercent = FMath::GetRangePct(UCustomGameInstance::GetMainPlayer()->WeaponsManager->CurWeapon->PreviousWeaponExp, ExpForNextLevel, CurExp);
	PlayerLevelText->SetText(FText::AsNumber(UCustomGameInstance::GetMainPlayer()->WeaponsManager->CurWeapon->CurWeaponLevel));
	ExpProgressText->SetText(FText::Format(NSLOCTEXT("Game", "ExpProgress", "{0} / {1}") , CurExp, ExpForNextLevel));
	if (CurPercent == 1)
	{
		CurPercent = 0;
	}
	ExpBar->SetPercent(CurPercent);
	
}





