// Fill out your copyright notice in the Description page of Project Settings.


#include "UpgradeModifiers.h"


FArrayFRarityModiferValues::FArrayFRarityModiferValues()
{
}

FRarityModiferValues FUpgradeModifiers::FindModiferValues(ERarity Rarity, EUpgradeType Type)
{
	if (auto foundUpgradeType = UpgradeTypeModiferValues.Find(Type))
	{
		FRarityModiferValues* foundModiferValue = foundUpgradeType->ModiferValues.FindByPredicate([&](const FRarityModiferValues Value)
		{
				return Value.Rarity == Rarity;
		});
		
		
		if (!foundModiferValue)
		{
			return FRarityModiferValues{.Rarity = ERarity::None,.MinValue = 0,.MaxValue = 0};
		}
		
		return *foundModiferValue;
	} 
	return FRarityModiferValues{.Rarity = ERarity::None,.MinValue = 0,.MaxValue = 0};

}
