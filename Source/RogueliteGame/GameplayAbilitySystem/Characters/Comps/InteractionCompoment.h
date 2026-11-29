
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "InteractionCompoment.generated.h"


class AInteractableBase;
class APlayerCharacterBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCheckForClosestInteractableDelegate);
UCLASS(Blueprintable, BlueprintType)

class ROGUELITEGAME_API UInteractionCompoment : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractionCompoment();

	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	APlayerCharacterBase * Owner;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<AInteractableBase*> Interactables;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	AInteractableBase* ClosestInteractable;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	AInteractableBase* PreviousClosestInteractable;

	void Delay();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void NewClosestInteractable();
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void AddInteractable(AInteractableBase* Interactable);
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, BlueprintCallable, BlueprintAssignable)
	FCheckForClosestInteractableDelegate CheckForClosestInteractableDelegate;
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void RemoveInteractable(AInteractableBase* Interactable);
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	bool HasInteractables();

	UFUNCTION( BlueprintCallable, Category = "Interact" )
	bool HasMultipleInteractables();
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void ClearClosestInteractable();
};
