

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
	CurWeapon->CurDamage = CurWeapon->WeaponData->Damage + CurWeaponUpgradeData.AttackDamageIncrease; 
	
	CurWeapon->CurAttackRate = 1 / FMath::Abs(CurWeapon->WeaponData-> AttackSpeed + CurWeaponUpgradeData.AttackSpeedIncrease);
	
	if (CurWeapon->Implements<URangedWeaponInterface>())
	{
		if (Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize >= Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease) return;
		
		Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + CurWeaponUpgradeData.MagazineSizeIncrease;
		Cast<ARangedWeaponComp>(CurWeapon)->ReloadController->ReloadMag(Cast<ARangedWeaponComp>(CurWeapon));
	}
}

