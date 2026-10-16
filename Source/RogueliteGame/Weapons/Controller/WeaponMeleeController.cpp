

#include "WeaponMeleeController.h"

#include "RogueliteGame/Weapons/Bases/MeleeWeaponComp.h"


UWeaponMeleeController::UWeaponMeleeController()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UWeaponMeleeController::BeginPlay()
{
	Super::BeginPlay();

	
}

void UWeaponMeleeController::SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(OwnerBase, OwnerSkeletalMesh);
}

void UWeaponMeleeController::TriggerComponent()
{
	if (OwnerPlayer->GetAbilitySystemComponent()-> HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("CD.Melee")))) return;
	
	FGameplayEventData Data;
	if (UWeaponManager* WeaponManager = OwnerPlayer->WeaponsManager; OwnerPlayer->
		GetAbilitySystemComponent() && WeaponManager)
	{
		Data.Target = WeaponManager->CurWeapon;
		Data.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Melee"));
		OwnerPlayer->GetAbilitySystemComponent()->HandleGameplayEvent(Data.EventTag, &Data);
	}	

	
}




