

#include "ExpInteractable.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"


AExpInteractable::AExpInteractable()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AExpInteractable::BeginPlay()
{
	Super::BeginPlay();
	
}

void AExpInteractable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AExpInteractable::Interact_Implementation(AActor* Initializer)
{
	Super::Interact_Implementation(Initializer);
	if ( ABaseWeaponComp* EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon )
	{
		HideInteractPrompt();
		SetLifeSpan(0.01f);
		EquippedWeapon -> FOnExpGained.Broadcast(200);
	}
}



