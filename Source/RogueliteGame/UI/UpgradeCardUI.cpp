// Fill out your copyright notice in the Description page of Project Settings.


#include "UpgradeCardUI.h"

#include "Components/TextBlock.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"

void UUpgradeCardUI::UpdateModiferValueText(FWeaponUpgradeDataValues UpgradeData)
{
	FString ModiferText = "";
	if (UpgradeData.MagazineSizeIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Mag Size\n +%i " ), UpgradeData.MagazineSizeIncrease);
	}
	if (UpgradeData.AttackSpeedIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Attack Speed \n  +%.3f "), UpgradeData.AttackSpeedIncrease);
	}
	if (UpgradeData.AttackDamageIncrease)
	{
		ModiferText += FString::Printf(TEXT("Damage \n +%.3f"), UpgradeData.AttackDamageIncrease);
	}
	if (UpgradeData.CritRateIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("CritRate \n +%.3f"), UpgradeData.CritRateIncrease);
	}
	if (UpgradeData.CritDamageIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("CritDamage \n +%.3f"), UpgradeData.CritDamageIncrease);
	}
	if (UpgradeData.ReserveAmmoIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("ReserveAmmo \n +%.3f"), UpgradeData.AttackDamageIncrease);
	}
	// if (UpgradeData.bHasHomingProjectiles)
	// {
	// 	ModiferText += FString::Printf(TEXT("Homing Projectiles \n"));
	// }
	ModiferTypeValueText->SetText(FText::FromString(ModiferText));
}
