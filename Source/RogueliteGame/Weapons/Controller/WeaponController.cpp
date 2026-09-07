// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponController.h"


// Sets default values for this component's properties
UWeaponController::UWeaponController()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWeaponController::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UWeaponController::TickComponent(float DeltaTime, ELevelTick TickType,
                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWeaponController::SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	OSkeletalMesh = OwnerSkeletalMesh; 
	OwnerPlayer = OwnerBase;
}



