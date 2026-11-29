
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Interactables/Base/InteractableBase.h"
#include "ExpInteractable.generated.h"

UCLASS()
class ROGUELITEGAME_API AExpInteractable : public AInteractableBase
{
	GENERATED_BODY()

public:
	AExpInteractable();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	virtual void Interact_Implementation(AActor* Initializer) override;


};
