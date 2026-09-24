#include "InteractionCompoment.h"

#include "../PlayerCharacterBase.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


UInteractionCompoment::UInteractionCompoment()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UInteractionCompoment::Delay()
{
	if (APlayerCharacterBase* PlayerCharacter = UCustomGameInstance::GetMainPlayer())
	{
		Owner = PlayerCharacter;
	}
}


// Called when the game starts
void UInteractionCompoment::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UInteractionCompoment::Delay);
	
	CheckForClosestInteractableDelegate.AddUniqueDynamic(this, &UInteractionCompoment::NewClosestInteractable);
}


void UInteractionCompoment::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UInteractionCompoment::NewClosestInteractable()
{
	AInteractableBase* ClosestInteractablePointer = nullptr;
	if (Interactables.Num() > 1)
	{
		ClosestInteractablePointer = Interactables[Interactables.Num() - 1];
		for (int i = 0; i < Interactables.Num(); i++)
		{
			if (Owner->GetDistanceTo(Interactables[i]) < Owner->GetDistanceTo(ClosestInteractable))
				ClosestInteractablePointer = Interactables[i];
		}
	}
	else if (Interactables.Num() == 1 )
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
	return !Interactables.IsEmpty();
}

bool UInteractionCompoment::HasMultipleInteractables()
{
	return Interactables.Num() > 1;
}

void UInteractionCompoment::ClearClosestInteractable()
{
	ClosestInteractable = nullptr;
}
