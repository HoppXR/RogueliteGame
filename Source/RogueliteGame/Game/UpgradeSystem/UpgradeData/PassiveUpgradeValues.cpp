// Fill out your copyright notice in the Description page of Project Settings.


#include "PassiveUpgradeValues.h"

UPassiveUpgradeValues::UPassiveUpgradeValues()
{
	for (EPassiveUpgradeType UType : TEnumRange<EPassiveUpgradeType>())
	{
		UpgradeTypeModiferValues.Add(UType, FArrayFRarityModiferValues());
	}
}
