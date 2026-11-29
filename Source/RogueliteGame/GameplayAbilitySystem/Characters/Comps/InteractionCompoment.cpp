#include "InteractionCompoment.h"

#include "RogueliteGame/Interactables/Base/InteractableBase.h"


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
	if (ClosestInteractable != nullptr) PreviousClosestInteractable = ClosestInteractable;
	if (Interactables.Num() > 0)
	{
		ClosestInteractable = Interactables[Interactables.Num() - 1];
		
		for (int i = 0; i < Interactables.Num(); i++)
		{
			auto CurrentInteractable = Interactables[i];
			if (Owner->GetDistanceTo(CurrentInteractable) < Owner->GetDistanceTo(ClosestInteractable))
			{
				ClosestInteractable = CurrentInteractable;
			}
		}
		if (PreviousClosestInteractable && PreviousClosestInteractable != ClosestInteractable)
		{
			PreviousClosestInteractable->HideInteractPrompt();
		}
		if (ClosestInteractable->CurInteractType == EInteractType::Press || ClosestInteractable->CurInteractType == EInteractType::Hold)
		{
			ClosestInteractable->ShowInteractPrompt();
		}
		else
		{
			ClosestInteractable->Interact_Implementation(Owner);
		}
	}
	PreviousClosestInteractable = nullptr;
}

void UInteractionCompoment::AddInteractable(AInteractableBase* Interactable)
{
	Interactables.AddUnique(Interactable);
}

void UInteractionCompoment::RemoveInteractable(AInteractableBase* Interactable)
{
	Interactable->HideInteractPrompt();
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
	if (ClosestInteractable == nullptr) return;
	ClosestInteractable->HideInteractPrompt();
	ClosestInteractable = nullptr;
}
