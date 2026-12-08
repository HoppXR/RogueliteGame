#include "InteractableUI.h"
#include "Components/TextBlock.h"

void UInteractableUI::SetInteractionPromptText(FName PromptText)
{
	if (InteractionPromptText != nullptr)
	{
		InteractionPromptText->SetText(FText::Format(NSLOCTEXT("Game", "Interactables", "Pick Up {0} "), FText::FromName(PromptText)));
	}
}
