
#include "InteractableBase.h"



AInteractableBase::AInteractableBase() 
{
	PrimaryActorTick.bCanEverTick = true;
	InteractPrompt = CreateDefaultSubobject<UWidgetComponent>("InteractWidgetComponent");
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	Cast<UInteractableUI>(InteractPrompt->GetUserWidgetObject())->SetInteractionPromptText(InteractableName);
	HideInteractPrompt();
	
}




void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableBase::ShowInteractPrompt()
{
	if (InteractPrompt == nullptr) return;
	InteractPrompt->SetVisibility(true);
}

void AInteractableBase::HideInteractPrompt()
{
	if (InteractPrompt == nullptr) return;
	InteractPrompt->SetVisibility(false);
}


void AInteractableBase::Interact_Implementation(AActor* Initializer)
{
	IInteractableInterface::Interact_Implementation(Initializer);
	if ( ABaseWeaponComp* EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon )
	{
	//	UCustomGameInstance::GetMainPlayer()->InteractionComponent->CheckForClosestInteractableDelegate.RemoveAll(this);
		HideInteractPrompt();
		SetLifeSpan(0.01f);
		EquippedWeapon -> FOnExpGained.Broadcast(200);
	}
}

