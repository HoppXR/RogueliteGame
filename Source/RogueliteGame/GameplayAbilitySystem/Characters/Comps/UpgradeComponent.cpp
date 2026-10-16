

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

void UUpgradeComponent::ApplyModifiers(FUpgradeData UpgradeData, ABaseWeaponComp* CurWeapon)
{
	switch (UpgradeData.UpgradeType)
	{
	case EUpgradeType::FlatDamage:
		CurWeapon->WeaponUpgradeData.AdditiveDamageIncrease += UpgradeData.ModValue;
		break;
	case EUpgradeType::MultiplicativeDamage:
		CurWeapon->WeaponUpgradeData.MultiplicativeDamageIncrease += UpgradeData.ModValue;
		break;
	case EUpgradeType::AttackSpeed:
		CurWeapon->WeaponUpgradeData.AttackSpeedIncrease += UpgradeData.ModValue;
		break;
	case EUpgradeType::ProjectileCount:
		CurWeapon->WeaponUpgradeData.ProjectileCountModifer += UpgradeData.ModValue;
		break;
	case EUpgradeType::MagazineSize:
		CurWeapon->WeaponUpgradeData.MagazineSizeIncrease += UpgradeData.ModValue;
		break;
	case EUpgradeType::ReserveAmmo:
		break;
	case EUpgradeType::HomingProjectiles:
		break;
	default: 
		break;
	}
	UCustomGameInstance::GetUpgradeSystemManager()->ReturnToAvailableUpgradeTypes(UpgradeData.UpgradeType);
}


void UUpgradeComponent::CalculateUpgradeModifiers(FWeaponUpgradeData UpgradeData, ABaseWeaponComp* CurWeapon)
{
	CurWeapon->CurDamage = CurWeapon->WeaponData->Damage + UpgradeData.AdditiveDamageIncrease *(1 +UpgradeData.MultiplicativeDamageIncrease) ; 
	if (CurWeapon->WeaponData-> AttackSpeed - UpgradeData.AttackSpeedIncrease >= 0)
	{
		CurWeapon->CurAttackRate = CurWeapon->WeaponData-> AttackSpeed - UpgradeData.AttackSpeedIncrease;
	}
	if (CurWeapon->Implements<URangedWeapon>())
	{
		Cast<ARangedWeaponComp>(CurWeapon)->CurShotsPerClick = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData-> ShotsPerClick + UpgradeData.ProjectileCountModifer;
		
		if (Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize >= Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + UpgradeData.MagazineSizeIncrease) return;
		Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + UpgradeData.MagazineSizeIncrease;
		Cast<ARangedWeaponComp>(CurWeapon)->ReloadController->ReloadMag(Cast<ARangedWeaponComp>(CurWeapon));
	}
}

