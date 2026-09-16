

#include "PlayerHudUI.h"

	
void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
	
	
	
}

void UPlayerHudUI::UpdateAmmoCounterText(int NewCurAmmo, int NewReserveAmmo)
{
	if (AmmoCounterText)
	{
		GEngine->AddOnScreenDebugMessage(-1,1.0f, FColor::Green,"AmmoCounterText Null");
		return;
	}
	AmmoCounterText->SetText(FText::Format(NSLOCTEXT("Game", "AmmoCount", "{0} / {1}"),NewCurAmmo, NewReserveAmmo));
}
