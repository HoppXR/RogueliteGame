
#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/MouseInteractions.h"
#include "RogueliteGame/Interfaces/InteractableInterface.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/UI/InteractableUI.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"

#include "InteractableBase.generated.h"

UCLASS()
class ROGUELITEGAME_API AInteractableBase : public AActor , public IInteractableInterface
{
	GENERATED_BODY()

public:
	AInteractableBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UWidgetComponent* InteractPrompt;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FHoverOverProperties FHoverOverProperties;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName InteractableName; 
public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void ShowInteractPrompt();
	
	UFUNCTION(BlueprintCallable)
	void HideInteractPrompt();
	
	
	virtual void Interact_Implementation(AActor* Initializer) override;
};
