

#include "InteractableUI.h"


void UInteractableUI::SetInteractionPromptText(FName PromptText)
{
	InteractionPromptText->SetText(FText::Format(NSLOCTEXT("Game", "Interactables", "Pick Up {0} "), FText::FromName(PromptText)));
}
