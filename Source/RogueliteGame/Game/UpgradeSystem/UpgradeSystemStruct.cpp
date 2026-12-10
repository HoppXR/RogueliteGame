#include "UpgradeSystemStruct.h"

#include "UpgradeData/PassiveUpgradeValues.h"


bool FPassiveUpgradeModifiers::FindModiferValues(ERarity Rarity, EPassiveUpgradeType Type,FWeaponUpgradeData& NewWeaponUpgradeData)
{
	NewWeaponUpgradeData = FWeaponUpgradeData();
	if (PassiveUpgradeValues->UpgradeTypeModiferValues.Contains(Type))
	{
	   FArrayFRarityModiferValues FRarityArray = PassiveUpgradeValues->UpgradeTypeModiferValues[Type] ; 
		if (FRarityArray.RarityModiferValues.Contains(Rarity))
		{
			NewWeaponUpgradeData.Rarity = Rarity;
			
			NewWeaponUpgradeData.UpgradeType = Type;
			
			FRarityModiferValues MinMaxValues = PassiveUpgradeValues-> UpgradeTypeModiferValues[Type].RarityModiferValues[Rarity];
			if (MinMaxValues.MaxValue == 0 ) return false;
			float GeneratedValue = FMath::RandRange(MinMaxValues.MinValue, MinMaxValues.MaxValue);
			
			if (Type == EPassiveUpgradeType::MagazineSize)
			{
				GeneratedValue = FMath::RoundToInt(GeneratedValue);
			}
			
			GeneratedValue = FMath::RoundToFloat(GeneratedValue * 100.0f) / 100.0f;
			
			switch (Type)
			{
			case EPassiveUpgradeType::AttackDamage: 
				NewWeaponUpgradeData.WeaponUpgradeData.AttackDamageIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::AttackSpeed:
				NewWeaponUpgradeData.WeaponUpgradeData.AttackSpeedIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::ReloadSpeed:
				NewWeaponUpgradeData.WeaponUpgradeData.ReloadSpeedIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::MagazineSize:
				NewWeaponUpgradeData.WeaponUpgradeData.MagazineSizeIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::ReserveAmmo:
				NewWeaponUpgradeData.WeaponUpgradeData.ReserveAmmoIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::CritRate:
				NewWeaponUpgradeData.WeaponUpgradeData.CritRateIncrease += GeneratedValue;
				break;
			case EPassiveUpgradeType::CritDamage:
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
