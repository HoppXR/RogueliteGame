

#include "PlayerPauseMenu.h"

#include "RogueliteGame/Game/CustomGameInstance.h"

void UPlayerPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();
	GEngine->AddOnScreenDebugMessage(-1,1000.0f, FColor::Cyan,"HELP");
	UCustomGameInstance::GetMainPlayer()->UILink->ShowPauseMenu.AddUniqueDynamic(this,&UPlayerPauseMenu::DisplayPauseMenu);

}

void UPlayerPauseMenu::DisplayPauseMenu(bool bIsVisible)
{
	GEngine->AddOnScreenDebugMessage(-1,1000.0f, FColor::Cyan,"HELP");
	ESlateVisibility SlateVisibility = ESlateVisibility::Collapsed;
	if (bIsVisible)
	{
		SlateVisibility = ESlateVisibility::Visible;
		
	}
	
	SetVisibility(SlateVisibility);
	
}


