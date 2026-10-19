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
	if (Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->bHasInfiniteReserves)
	{
		CurWeapon->CurAmmo = CurWeapon->CurMagSize;
		
		OwnerPlayer->UpdateAmmo.Broadcast(Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->bHasInfiniteReserves,CurWeapon->CurAmmo, CurWeapon->CurReserveAmmo);
		return;
	}
	
	CurWeapon->RemainingAmmo = CurWeapon->CurAmmo;
	
	int AmmoToLoad = CurWeapon->CurMagSize - CurWeapon->RemainingAmmo;
	if (CurWeapon->RemainingAmmo < CurWeapon->CurMagSize  && !CurWeapon->CurReserveAmmo - (CurWeapon->CurMagSize - CurWeapon->RemainingAmmo) <= 0 && CurWeapon->CurReserveAmmo != 0 )
	{
		CurWeapon->CurAmmo += AmmoToLoad;
		CurWeapon->CurReserveAmmo -= FMath::Min(AmmoToLoad,CurWeapon->CurReserveAmmo);
	}
	OwnerPlayer->UpdateAmmo.Broadcast(Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->bHasInfiniteReserves,CurWeapon->CurAmmo, CurWeapon->CurReserveAmmo);
}
