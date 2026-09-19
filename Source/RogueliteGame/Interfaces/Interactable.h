
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"

UINTERFACE()
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ROGUELITEGAME_API IInteractable
{
	GENERATED_BODY()

public:
	
	UFUNCTION( BlueprintCallable, BlueprintNativeEvent, Category = "Interact" )
	void Interact(AActor* Initializer);
};
