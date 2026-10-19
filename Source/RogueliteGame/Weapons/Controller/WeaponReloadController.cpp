#include "WeaponReloadController.h"
#include "WeaponManager.h"

UWeaponReloadController::UWeaponReloadController()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWeaponReloadController::BeginPlay()
{
	Super::BeginPlay();
}

void UWeaponReloadController::TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UWeaponReloadController::SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(Owner, OwnerSkeletalMesh);
}

void UWeaponReloadController::TriggerComponent()
{
	FGameplayEventData Data;
	if (UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>(); OwnerPlayer->
		GetAbilitySystemComponent() && WeaponManager)
	{
		Data.Target = WeaponManager->CurWeapon;
		Data.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Reload"));
		OwnerPlayer->GetAbilitySystemComponent()->HandleGameplayEvent(Data.EventTag, &Data);
	}
}

void UWeaponReloadController::ReloadMag(ARangedWeaponComp* CurWeapon)
{
	CurWeapon->RemainingAmmo = CurWeapon->CurAmmo;
	
	if (CurWeapon->RemainingAmmo < CurWeapon->CurMagSize  && !CurWeapon->CurReserveAmmo - (CurWeapon->CurMagSize - CurWeapon->RemainingAmmo) < 0 )
	{
		CurWeapon->CurAmmo = CurWeapon->CurMagSize;
		CurWeapon->CurReserveAmmo -= FMath::Clamp(CurWeapon->CurMagSize - CurWeapon->RemainingAmmo, 0.0f,CurWeapon->CurReserveAmmo);
	}
	else
	{
		CurWeapon->CurAmmo = CurWeapon->CurReserveAmmo;
		CurWeapon->CurReserveAmmo = 0;
	}
	OwnerPlayer->UpdateAmmo.Broadcast(CurWeapon->CurAmmo, CurWeapon->CurReserveAmmo);

}
