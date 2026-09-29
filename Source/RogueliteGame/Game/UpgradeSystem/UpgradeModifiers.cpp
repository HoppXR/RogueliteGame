// Fill out your copyright notice in the Description page of Project Settings.


#include "UpgradeModifiers.h"


FArrayFRarityModiferValues::FArrayFRarityModiferValues()
{
}

FRarityModiferValues FUpgradeModifiers::FindModiferValues(ERarity Rarity, EUpgradeType Type)
{
	
	auto foundModiferValue = UpgradeTypeModiferValues.Find(Type)->ModiferValues.FindByPredicate([&](const FRarityModiferValues Value)
	{
		return Value.Rarity == Rarity;
	});
	
	if (foundModiferValue)
	{
		return *foundModiferValue;
	}
	return *foundModiferValue;
}



