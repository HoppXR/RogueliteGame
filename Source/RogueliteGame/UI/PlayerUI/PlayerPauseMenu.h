
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerPauseMenu.generated.h"

UCLASS()
class ROGUELITEGAME_API UPlayerPauseMenu : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;

public:
	
	UFUNCTION()
	void DisplayPauseMenu(bool bVisible);
	
};
