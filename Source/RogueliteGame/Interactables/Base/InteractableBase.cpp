
#include "InteractableBase.h"

#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "RogueliteGame/UI/InteractableUI.h"


class ABaseWeaponComp;

AInteractableBase::AInteractableBase() 
{
	PrimaryActorTick.bCanEverTick = true;
	InteractPrompt = CreateDefaultSubobject<UWidgetComponent>("InteractWidgetComponent");
	InteractionPromptArea = CreateDefaultSubobject<UBoxComponent>("PromptArea");
	InteractableMesh = CreateDefaultSubobject<UStaticMeshComponent>("InteractableMesh");

	InteractionPromptArea -> SetupAttachment(InteractPrompt.Get());
	InteractableMesh -> SetupAttachment(InteractionPromptArea);
} 

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
	if(InteractPrompt->GetUserWidgetObject() != nullptr)
	{
		HideInteractPrompt();
		Cast<UInteractableUI>(InteractPrompt->GetUserWidgetObject())->SetInteractionPromptText(InteractableName);
	}
}


void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableBase::ShowInteractPrompt()
{
	if (!IsValid(InteractPrompt->GetUserWidgetObject()) || InteractPrompt->GetUserWidgetObject() == nullptr) return;
	InteractPrompt->SetVisibility(true);
}

void AInteractableBase::HideInteractPrompt()
{
	if (!IsValid(InteractPrompt->GetUserWidgetObject()) || InteractPrompt->GetUserWidgetObject() == nullptr ) return;
	InteractPrompt->SetVisibility(false);
}


void AInteractableBase::Interact_Implementation(AActor* Initializer)
{
	IInteractableInterface::Interact_Implementation(Initializer);
}

