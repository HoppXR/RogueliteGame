// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableBase.h"

#include "RogueliteGame/Weapons/Controller/WeaponManager.h"


// Sets default values
AInteractableBase::AInteractableBase() 
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AInteractableBase::Interact_Implementation(AActor* Initializer)
{
	IInteract::Interact_Implementation(Initializer);
	auto EquippedWeapon = Initializer -> GetComponentByClass<UWeaponManager>() -> CurWeapon ;
	if ( EquippedWeapon)
	{
		EquippedWeapon -> FOnExpGained.Broadcast(200);
		Destroy();
	}
}

