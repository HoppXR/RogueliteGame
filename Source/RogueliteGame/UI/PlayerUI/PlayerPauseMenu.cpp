

#include "PlayerPauseMenu.h"

void UPlayerPauseMenu::ShowPauseMenu(bool bIsVisible)
{
	ESlateVisibility SlateVisibility = ESlateVisibility::Collapsed;
	if (bIsVisible)
	{
		SlateVisibility = ESlateVisibility::Visible;
		
	}
	
	SetVisibility(SlateVisibility);
	
}
