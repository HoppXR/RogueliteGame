

#include "AmmoInteractable.h"

#include "Components/BoxComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"


AAmmoInteractable::AAmmoInteractable()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAmmoInteractable::BeginPlay()
{
	Super::BeginPlay();
}

void AAmmoInteractable::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AAmmoInteractable::Interact_Implementation(AActor* Initializer)
{
	Super::Interact_Implementation(Initializer);
	if ( UWeaponManager* WeaponManager = Initializer -> GetComponentByClass<UWeaponManager>())
	{
		if (!WeaponManager->CurWeapon -> Implements<URangedWeaponInterface>()) return;;
		ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(WeaponManager->CurWeapon);
		if (CurRangedWeapon -> CurReserveAmmo < CurRangedWeapon ->MaxReserveAmmo && !CurRangedWeapon->RangedWeaponData->bHasInfiniteReserves)
		{
			AddedAmmo = CurRangedWeapon ->CurReserveAmmo + FMath::Clamp(FMath::CeilToInt(CurRangedWeapon->MaxReserveAmmo * AmmoPercentageToAdd) , 0 , CurRangedWeapon->MaxReserveAmmo); 
		
			CurRangedWeapon ->CurReserveAmmo = FMath::Clamp (CurRangedWeapon ->CurReserveAmmo + AddedAmmo, 0 , CurRangedWeapon->MaxReserveAmmo);
			
			UCustomGameInstance::GetMainPlayer()->UpdateAmmo.Broadcast(CurRangedWeapon -> RangedWeaponData->bHasInfiniteReserves,CurRangedWeapon->CurAmmo, CurRangedWeapon->CurReserveAmmo);
			SetLifeSpan(0.01f);
		}
		
	}
}

