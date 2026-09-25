

#include "UpgradeComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"



UUpgradeComponent::UUpgradeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UUpgradeComponent::BeginPlay()
{
	Super::BeginPlay();
	Cast<APlayerCharacterBase>(GetOwner())-> UpdateModifiers.AddUniqueDynamic(this, &UUpgradeComponent::CalculateUpgradeModifiers);
}


void UUpgradeComponent::CalculateUpgradeModifiers(FWeaponUpgradeData UpgradeData, ABaseWeaponComp* CurWeapon)
{
	CurWeapon->CurDamage = CurWeapon->WeaponData->Damage + UpgradeData.AdditiveDamageIncrease * UpgradeData.MultiplicativeDamageIncrease; 
	CurWeapon->CurAttackRate = CurWeapon->WeaponData-> AttackSpeed + UpgradeData.AttackSpeedIncrease;
	if (CurWeapon->Implements<URangedWeapon>())
	{
		Cast<ARangedWeaponComp>(CurWeapon)->CurShotsPerClick = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData-> ShotsPerClick + UpgradeData.ProjectileCountModifer;
		Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize = Cast<ARangedWeaponComp>(CurWeapon)->RangedWeaponData->MagSize + UpgradeData.MagazineSizeIncrease;
		
	}
}

