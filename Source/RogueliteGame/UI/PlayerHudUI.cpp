

#include "PlayerHudUI.h"

	
void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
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
	
void UPlayerHudUI::UpdateAmmoCounterText(int NewCurAmmo, int NewReserveAmmo)
{
	if (!AmmoCounterText)
	{
		GetWorld()->GetTimerManager() .SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this,[this,NewCurAmmo,NewReserveAmmo]()
		{
			GEngine->AddOnScreenDebugMessage(-1,1.0f, FColor::Green,"AmmoCounterText Null on this tick");
			UpdateAmmoCounterText(NewCurAmmo,NewReserveAmmo);
		}));
		return;
	}
	AmmoCounterText->SetText(FText::Format(NSLOCTEXT("Game", "AmmoCount", "{0} / {1}"),NewCurAmmo, NewReserveAmmo));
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
	AmmoCounterText->SetVisibility(bIsHidden);
}





