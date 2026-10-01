
#include "InteractableBase.h"

#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/Comps/InteractionCompoment.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"


AInteractableBase::AInteractableBase() 
{
	PrimaryActorTick.bCanEverTick = true;
	InteractPrompt = CreateDefaultSubobject<UWidgetComponent>("InteractWidgetComponent");
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	HideInteractPrompt();
	
}




void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableBase::ShowInteractPrompt()
{
	InteractPrompt->SetVisibility(true);
}

void AInteractableBase::HideInteractPrompt()
{
	InteractPrompt->SetVisibility(false);
}


void AInteractableBase::Interact_Implementation(AActor* Initializer)
{
	IInteractable::Interact_Implementation(Initializer);
	if ( ABaseWeaponComp* EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon)
	{
		UCustomGameInstance::GetMainPlayer()->InteractionComponent->CheckForClosestInteractableDelegate.RemoveAll(this);
		HideInteractPrompt();
		Destroy();
		EquippedWeapon -> FOnExpGained.Broadcast(200);
	}
}

