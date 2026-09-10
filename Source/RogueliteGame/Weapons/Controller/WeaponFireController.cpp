

#include "WeaponFireController.h"


UWeaponFireController::UWeaponFireController()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UWeaponFireController::BeginPlay()
{
	Super::BeginPlay();
}


void UWeaponFireController::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UWeaponFireController::SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(Owner, OwnerSkeletalMesh);
}

void UWeaponFireController::TriggerComponent()
{
	FGameplayEventData Data;
	if (UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>(); OwnerPlayer->
		GetAbilitySystemComponent() && WeaponManager)
	{
		Data.Target = WeaponManager->CurWeapon;
		Data.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Fire"));
		Data.OptionalObject = WeaponManager;
		OwnerPlayer->GetAbilitySystemComponent()->HandleGameplayEvent(Data.EventTag, &Data);
	}
}

