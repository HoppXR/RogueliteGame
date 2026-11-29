
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/Interfaces/InteractableInterface.h"


#include "InteractableBase.generated.h"

class UBoxComponent;
class UWidgetComponent;

UENUM(BlueprintType)
enum class EInteractType : uint8
{
	Press,
	Hold,
	Collide,
	None,
};


UCLASS()
class ROGUELITEGAME_API AInteractableBase : public AActor , public IInteractableInterface
{
	GENERATED_BODY()

public:
	AInteractableBase();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EInteractType CurInteractType;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TWeakObjectPtr<UWidgetComponent> InteractPrompt;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName InteractableName; 

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UBoxComponent* InteractionPromptArea;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* InteractableMesh;
	
public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	virtual void ShowInteractPrompt();
	
	UFUNCTION(BlueprintCallable)
	virtual void HideInteractPrompt();
	
	virtual void Interact_Implementation(AActor* Initializer) override;
};
