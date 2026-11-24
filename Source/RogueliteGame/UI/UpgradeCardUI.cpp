// Fill out your copyright notice in the Description page of Project Settings.


#include "UpgradeCardUI.h"

#include "Components/TextBlock.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"

void UUpgradeCardUI::UpdateModiferValueText(FWeaponUpgradeDataValues UpgradeData)
{
	FString ModiferText = "";
	if (UpgradeData.MagazineSizeIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Mag Size\n + %i"), UpgradeData.MagazineSizeIncrease);
	}
	if (UpgradeData.AttackSpeedIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Attack Speed \n + %.2f %%"), UpgradeData.AttackSpeedIncrease * 100);
	}
	if (UpgradeData.AttackDamageIncrease)
	{
		ModiferText += FString::Printf(TEXT("Damage \n + %.2f"), UpgradeData.AttackDamageIncrease);
	}
	if (UpgradeData.CritRateIncrease > 0)
	{
		
		ModiferText += FString::Printf(TEXT("Crit Rate \n + %.2f %%"), UpgradeData.CritRateIncrease * 100);
	}
	if (UpgradeData.CritDamageIncrease > 0)
	{
		if (FMath::IsNearlyEqual(UpgradeData.CritDamageIncrease, FMath::RoundToFloat(UpgradeData.CritDamageIncrease)))
		{
			ModiferText += FString::Printf(TEXT("Attack Speed \n + %.0f %%"), UpgradeData.CritDamageIncrease * 100);
		}
		ModiferText += FString::Printf(TEXT("Crit Damage \n + %.2f %%"), UpgradeData.CritDamageIncrease * 100);
	}
	if (UpgradeData.ReserveAmmoIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Reserve Ammo \n + %i"), UpgradeData.ReserveAmmoIncrease);
	}
	
	ModiferTypeValueText->SetText(FText::FromString(ModiferText));
}
