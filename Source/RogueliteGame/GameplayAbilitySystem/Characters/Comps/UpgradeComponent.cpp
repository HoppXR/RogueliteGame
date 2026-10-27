

#include "UpgradeComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemManager.h"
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
	CurWeapon->CurDamage = CurWeapon->WeaponData->Damage + CurWeaponUpgradeData.AdditiveDamageIncrease *(1 +CurWeaponUpgradeData.MultiplicativeDamageIncrease) ; 
	if (CurWeapon->WeaponData-> AttackSpeed - CurWeaponUpgradeData.AttackSpeedIncrease >= 0)
	{
		CurWeapon->CurAttackRate = CurWeapon->WeaponData-> AttackSpeed - CurWeaponUpgradeData.AttackSpeedIncrease;
	}
	if (CurWeapon->Implements<URangedWeaponInterface>())
	{
		Cast<ARangedWeaponComp>(CurWeapon)->CurShotsPerClick = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData-> ShotsPerClick + CurWeaponUpgradeData.ProjectileCountModifer;
		
		if (Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize >= Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease) return;
		
		Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease;
		Cast<ARangedWeaponComp>(CurWeapon)->ReloadController->ReloadMag(Cast<ARangedWeaponComp>(CurWeapon));
	}
}

