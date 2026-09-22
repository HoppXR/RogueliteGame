
#include "InteractableBase.h"

#include "RogueliteGame/GameplayAbilitySystem/Characters/Comps/InteractionCompoment.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"


AInteractableBase::AInteractableBase() 
{
	PrimaryActorTick.bCanEverTick = true;
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
}

void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableBase::Interact_Implementation(AActor* Initializer)
{
	if ( ABaseWeaponComp* EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon)
	{
		Destroy();
		EquippedWeapon -> FOnExpGained.Broadcast(200);
		//Initializer ->GetComponentByClass<UInteractionCompoment>()->CheckForClosestInteractableDelegate.Broadcast();
	}
}

