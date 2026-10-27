#include "UpgradeSystemStruct.h"


bool FUpgradeModifiers::FindModiferValues(ERarity Rarity, EUpgradeType Type,FWeaponUpgradeData& NewWeaponUpgradeData)
{
	NewWeaponUpgradeData = FWeaponUpgradeData();
	if (UpgradeTypeModiferValues.Contains(Type))
	{
	   FArrayFRarityModiferValues FRarityArray = UpgradeTypeModiferValues[Type] ; 
		if (FRarityArray.RarityModiferValues.Contains(Rarity))
		{
			NewWeaponUpgradeData.Rarity = Rarity;
			
			NewWeaponUpgradeData.UpgradeType = Type;
			
			FRarityModiferValues MinMaxValues = UpgradeTypeModiferValues[Type].RarityModiferValues[Rarity];
			
			float GeneratedValue = FMath::RandRange(MinMaxValues.MinValue, MinMaxValues.MaxValue);
			
			if (Type == EUpgradeType::ProjectileCount || Type == EUpgradeType::MagazineSize)
			{
				GeneratedValue = FMath::RoundToInt(GeneratedValue);
			}
			
			GeneratedValue = FMath::RoundToFloat(GeneratedValue * 1000) / 1000;
			
			switch (Type)
			{
			case EUpgradeType::FlatDamage: 
				NewWeaponUpgradeData.WeaponUpgradeData.AdditiveDamageIncrease += GeneratedValue;
				break;
			case EUpgradeType::MultiplicativeDamage :
				NewWeaponUpgradeData.WeaponUpgradeData.MultiplicativeDamageIncrease += GeneratedValue;
				break;
			case EUpgradeType::AttackSpeed:
				NewWeaponUpgradeData.WeaponUpgradeData.AttackSpeedIncrease += GeneratedValue;
				break;
				
				
			case EUpgradeType::ProjectileCount:
				NewWeaponUpgradeData.WeaponUpgradeData.ProjectileCountModifer += GeneratedValue;
				break;
			case EUpgradeType::MagazineSize:
				NewWeaponUpgradeData.WeaponUpgradeData.MagazineSizeIncrease += FMath::RoundToInt(GeneratedValue);
				break;
			case EUpgradeType::ReserveAmmo:
				//NewWeaponUpgradeData.WeaponUpgradeData.AdditiveDamageIncrease += FMath::RoundToInt(GeneratedValue);
				break;
			case EUpgradeType::HomingProjectiles:
				//NewWeaponUpgradeData.WeaponUpgradeData.AdditiveDamageIncrease += GeneratedValue;
				break;
			default:
				break;
			}
			return true;
		}
		return false;
	}
	return false;
}
