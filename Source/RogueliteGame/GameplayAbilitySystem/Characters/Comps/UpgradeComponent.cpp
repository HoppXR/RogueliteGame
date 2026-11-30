

#include "UpgradeComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemManager.h"
#include "RogueliteGame/Interfaces/MeleeWeaponInterface.h"
#include "RogueliteGame/Weapons/Bases/MeleeWeaponComp.h"
#include "RogueliteGame/Weapons/Controller/WeaponReloadController.h"


UUpgradeComponent::UUpgradeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UUpgradeComponent::BeginPlay()
{
	Super::BeginPlay();
	Cast<APlayerCharacterBase>(GetOwner())-> UpdateModifiers.AddUniqueDynamic(this, &UUpgradeComponent::CalculateUpgradeModifiers);
}

void UUpgradeComponent::ApplyModifiers(FWeaponUpgradeData UpgradeData, ABaseWeaponComp* CurWeapon)
{
	CurWeapon->WeaponUpgradeData += UpgradeData.WeaponUpgradeData;
	UCustomGameInstance::GetUpgradeSystemManager()->ReturnToAvailableUpgradeTypes(UpgradeData.UpgradeType);
}


void UUpgradeComponent::CalculateUpgradeModifiers(FWeaponUpgradeDataValues CurWeaponUpgradeData, ABaseWeaponComp* CurWeapon)
{
	CurWeapon->CurDamage = CurWeapon->WeaponData->Damage + CurWeaponUpgradeData.AttackDamageIncrease; 
	
	
	CurWeapon->CurCritRate = CurWeapon-> WeaponData-> CritRate + CurWeaponUpgradeData.CritRateIncrease;
	
	CurWeapon->CurCritDamage = 1 + (CurWeapon-> WeaponData->CritDamage + CurWeaponUpgradeData.CritDamageIncrease);
	
	if (CurWeapon->Implements<URangedWeaponInterface>())
	{
		auto RangedWeapon = Cast<ARangedWeaponComp>(CurWeapon);
		CurWeapon->CurAttackRate = 1 / FMath::Abs(CurWeapon->WeaponData-> AttackSpeed + CurWeaponUpgradeData.AttackSpeedIncrease);
		bool bShouldReload = false;
		if (RangedWeapon->CurMagSize < RangedWeapon->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease)
		{
			RangedWeapon->CurMagSize = RangedWeapon->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease;
			bShouldReload = true;
		}
		if (RangedWeapon->MaxReserveAmmo < RangedWeapon->RangedWeaponData->ReserveAmmo + CurWeaponUpgradeData.ReserveAmmoIncrease)
		{
			if (RangedWeapon->CurReserveAmmo == RangedWeapon->MaxReserveAmmo )
			{
				RangedWeapon->CurReserveAmmo = RangedWeapon->RangedWeaponData->ReserveAmmo + CurWeaponUpgradeData.ReserveAmmoIncrease;
			}
			RangedWeapon->MaxReserveAmmo = RangedWeapon->RangedWeaponData->ReserveAmmo + CurWeaponUpgradeData.ReserveAmmoIncrease;
			UCustomGameInstance::GetMainPlayer()->UpdateAmmo.Broadcast(RangedWeapon->RangedWeaponData->bHasInfiniteReserves,RangedWeapon->CurAmmo,RangedWeapon->CurReserveAmmo);
		}
		if (!bShouldReload) return;
		RangedWeapon->ReloadController->ReloadMag(RangedWeapon);
	}
	if (CurWeapon->Implements<UMeleeWeaponInterface>())
	{
		auto MeleeWeapon = Cast<AMeleeWeaponComp>(CurWeapon);
		
		MeleeWeapon->CurAttackRate = MeleeWeapon->CurAttackMontages[MeleeWeapon->AttackComboIndex]->GetPlayLength() / MeleeWeapon->MeleeWeaponData->AttackSpeed * (1 + CurWeaponUpgradeData.AttackSpeedIncrease);
		
	}

}

