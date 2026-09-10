// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractionCompoment.h"

#include "../PlayerCharacterBase.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


// Sets default values for this component's properties
UInteractionCompoment::UInteractionCompoment()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UInteractionCompoment::Delay()
{
	if (APlayerCharacterBase* PlayerCharacter = UCustomGameInstance ::GetMainPlayer() )
	{
		Owner = PlayerCharacter;
	}
}


// Called when the game starts
void UInteractionCompoment::BeginPlay()
{
	Super::BeginPlay(); 
	
	GetWorld() -> GetTimerManager().SetTimerForNextTick(this,&UInteractionCompoment::Delay);

	
	CheckForClosestInteractableDelegate.AddUniqueDynamic(this, &UInteractionCompoment::NewClosestInteractable);
	
}


// Called every frame
void UInteractionCompoment::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInteractionCompoment::NewClosestInteractable()
{
	AInteractableBase* ClosestInteractablePointer;
	if (Interactables.Num() > 1)
	{
		ClosestInteractablePointer = Interactables[Interactables.Num() - 1];
		for (int i = 0; i < Interactables.Num(); i++)
		{
			if (Owner -> GetDistanceTo(Interactables[i]) <  Owner ->GetDistanceTo(ClosestInteractable)) ClosestInteractablePointer = Interactables[i];
		}
	}
	else
	{
		ClosestInteractablePointer = Interactables[Interactables.Num() - 1];
	}
	ClosestInteractable = ClosestInteractablePointer;
}

void UInteractionCompoment::AddInteractable(AInteractableBase* Interactable)
{
	Interactables.AddUnique(Interactable);
}

void UInteractionCompoment::RemoveInteractable(AInteractableBase* Interactable)
{
	Interactables.Remove(Interactable);
}

bool UInteractionCompoment::HasInteractables()
{
	return  !Interactables.IsEmpty();
}

bool UInteractionCompoment::HasMultipleInteractables()
{
	return  Interactables.Num() > 1;
}






