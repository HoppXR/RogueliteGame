

#include "InteractableUI.h"


void UInteractableUI::SetInteractionPromptText(FName PromptText)
{
	InteractionPromptText->SetText(FText::Format(NSLOCTEXT("Game", "Interactables", " Use {0}? "), FText::FromName(PromptText)));
}
