// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponFireController.h"


// Sets default values for this component's properties
UWeaponFireController::UWeaponFireController()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWeaponFireController::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UWeaponFireController::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWeaponFireController::SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(Owner, OwnerSkeletalMesh);
}

void UWeaponFireController::TriggerComponent()
{
	if (OwnerMesh && OwnerMesh -> GetAbilitySystemComponent())
	{
		OwnerMesh -> GetAbilitySystemComponent()-> HandleGameplayEvent(Payload.EventTag, &Payload);
	}
}

