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
	FGameplayEventData Data;
	if (UWeaponManager* WeaponManager =  OwnerPlayer -> GetComponentByClass<UWeaponManager>(); OwnerPlayer -> GetAbilitySystemComponent() && WeaponManager )
	{
		Data.Target = WeaponManager -> CurWeapon ;
		Data.EventTag =  FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Fire")) ;
		Data.OptionalObject = WeaponManager;

		OwnerPlayer -> GetAbilitySystemComponent() -> HandleGameplayEvent(Data.EventTag, &Data);
	}
	
	/*
	if (!OwnerPlayer)
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f, FColor::Green,"Owner  inval ");
		return;
	}

	if (OwnerPlayer)
	{
		if (OwnerPlayer->GetAbilitySystemComponent())
		{
			FGameplayEventData Payload;
			Payload.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Fire"));
	
			auto WeaponManger = OwnerPlayer -> GetComponentByClass<UWeaponManager>();
			Payload.Target = WeaponManger -> CurWeapon;
			Payload.OptionalObject = WeaponManger;
			if (OwnerPlayer && OwnerPlayer -> GetAbilitySystemComponent())
			{
				OwnerPlayer -> GetAbilitySystemComponent()-> HandleGameplayEvent(Payload.EventTag, &Payload);
			}
		}
	//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f, FColor::Green,"Ability sys comp  inval ");
	}*/
//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f, FColor::Green,"Owner or Ability System Component inval ");
	
}

