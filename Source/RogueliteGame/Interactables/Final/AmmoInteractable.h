
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Interactables/Base/InteractableBase.h"
#include "AmmoInteractable.generated.h"

UCLASS()
class ROGUELITEGAME_API AAmmoInteractable : public AInteractableBase
{
	GENERATED_BODY()

public:
	AAmmoInteractable();

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	float AmmoPercentageToAdd;
	
protected:
	
	UPROPERTY(BlueprintReadOnly)
	int AddedAmmo;
	
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	
	virtual void Interact_Implementation(AActor* Initializer) override;
};
