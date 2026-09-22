

#include "PlayerHudUI.h"

	
void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
	
	
	
}

void UPlayerHudUI::HideAmmoUI(bool bHide)
{
	ESlateVisibility bIsHidden = ESlateVisibility::Visible;

	if (bHide)
	{
		bIsHidden = ESlateVisibility::Hidden;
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

void UPlayerHudUI::UpdateNameText(FName NewName)
{
	if (!WeaponNameText)
	{
		GEngine->AddOnScreenDebugMessage(-1,1.0f, FColor::Green,"WeaponName Null");
		return;
	}
	WeaponNameText->SetText(FText::FromName(NewName));
}


