
#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/Interfaces/Interactable.h"
#include "InteractableBase.generated.h"

UCLASS()
class ROGUELITEGAME_API AInteractableBase : public AActor , public IInteractable
{
	GENERATED_BODY()

public:
	AInteractableBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UWidgetComponent* InteractPrompt;
	
public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void ShowInteractPrompt();
	
	UFUNCTION(BlueprintCallable)
	void HideInteractPrompt();
	
	
	virtual void Interact_Implementation(AActor* Initializer) override;
};
