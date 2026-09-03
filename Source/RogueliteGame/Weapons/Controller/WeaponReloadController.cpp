// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponReloadController.h"

#include "WeaponManager.h"


// Sets default values for this component's properties
UWeaponReloadController::UWeaponReloadController()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UWeaponReloadController::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UWeaponReloadController::TickComponent(float DeltaTime, ELevelTick TickType,
                                            FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWeaponReloadController::SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(Owner, OwnerSkeletalMesh);
}

void UWeaponReloadController::TriggerComponent()
{
	FGameplayEventData Data;
	if (UWeaponManager* WeaponManager =  OwnerMesh -> GetComponentByClass<UWeaponManager>(); OwnerMesh -> GetAbilitySystemComponent() && WeaponManager )
	{
		Data.Target = WeaponManager -> CurWeapon ;
		Data.EventTag =  FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Reload")) ;
		OwnerMesh -> AbilitySystemComponent -> HandleGameplayEvent(Data.EventTag, &Data);
	}
}



