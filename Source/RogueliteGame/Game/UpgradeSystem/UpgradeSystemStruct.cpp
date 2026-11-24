#include "UpgradeSystemStruct.h"

#include "GameplayTagsManager.h"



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
			if (MinMaxValues.MaxValue == 0 ) return false;
			float GeneratedValue = FMath::RandRange(MinMaxValues.MinValue, MinMaxValues.MaxValue);
			
			if (Type == EUpgradeType::MagazineSize)
			{
				GeneratedValue = FMath::RoundToInt(GeneratedValue);
			}
			
			GeneratedValue = FMath::RoundToFloat(GeneratedValue * 100.0f) / 100.0f;
			
			switch (Type)
			{
			case EUpgradeType::AttackDamage: 
				NewWeaponUpgradeData.WeaponUpgradeData.AttackDamageIncrease += GeneratedValue;
				break;
			case EUpgradeType::AttackSpeed:
				NewWeaponUpgradeData.WeaponUpgradeData.AttackSpeedIncrease += GeneratedValue;
				break;
			case EUpgradeType::ReloadSpeed:
				NewWeaponUpgradeData.WeaponUpgradeData.ReloadSpeedIncrease += GeneratedValue;
				break;
			case EUpgradeType::MagazineSize:
				NewWeaponUpgradeData.WeaponUpgradeData.MagazineSizeIncrease += GeneratedValue;
				break;
			case EUpgradeType::ReserveAmmo:
				NewWeaponUpgradeData.WeaponUpgradeData.ReserveAmmoIncrease += GeneratedValue;
				break;
			case EUpgradeType::CritRate:
				NewWeaponUpgradeData.WeaponUpgradeData.CritRateIncrease += GeneratedValue;
				break;
			case EUpgradeType::CritDamage:
				NewWeaponUpgradeData.WeaponUpgradeData.CritDamageIncrease += GeneratedValue;
			default:
				break;
		
			}
			return true;
		}
		return false;
	}
	return false;
}
