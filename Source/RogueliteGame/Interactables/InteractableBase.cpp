
#include "InteractableBase.h"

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
	IInteractable::Interact_Implementation(Initializer);
	if ( ABaseWeaponComp* EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon)
	{
		EquippedWeapon -> FOnExpGained.Broadcast(200);
		Destroy();
	}
}

