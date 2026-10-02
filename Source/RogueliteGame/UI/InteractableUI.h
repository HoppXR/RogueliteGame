
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "InteractableUI.generated.h"

/**
 *       
 */
UCLASS()
class ROGUELITEGAME_API UInteractableUI : public UUserWidget
{
	GENERATED_BODY()
	
	public:
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* InteractionPromptText;
	
	UFUNCTION(BlueprintCallable)
	void SetInteractionPromptText(FName PromptText);
};
