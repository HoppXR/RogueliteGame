
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

UINTERFACE()
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ROGUELITEGAME_API IInteractableInterface
{
	GENERATED_BODY()

public:
	
	UFUNCTION( BlueprintCallable, BlueprintNativeEvent, Category = "Interact" )
	void Interact(AActor* Initializer);
};
