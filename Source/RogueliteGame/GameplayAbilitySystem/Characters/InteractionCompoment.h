// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Interactables/InteractableBase.h"
#include "InteractionCompoment.generated.h"


class APlayerCharacterBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FCheckForClosestInteractableDelegate);
UCLASS(Blueprintable, BlueprintType)
class ROGUELITEGAME_API UInteractionCompoment : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInteractionCompoment();

protected:
	void Delay();
	// Called when the game starts
	virtual void BeginPlay() override;
public:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	APlayerCharacterBase * Owner;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<AInteractableBase*> Interactables;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	AInteractableBase* ClosestInteractable;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void NewClosestInteractable();
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void AddInteractable(AInteractableBase* Interactable);
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	FCheckForClosestInteractableDelegate CheckForClosestInteractableDelegate;
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	void RemoveInteractable(AInteractableBase* Interactable);
	
	UFUNCTION( BlueprintCallable, Category = "Interact" )
	bool HasInteractables();

	UFUNCTION( BlueprintCallable, Category = "Interact" )
	bool HasMultipleInteractables();
};
