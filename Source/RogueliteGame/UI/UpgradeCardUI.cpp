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
	if (UpgradeData.MultiplicativeDamageIncrease > 0)
	{
		ModiferText += FString::Printf(TEXT("Damage \n +%.3f%% "), UpgradeData.MultiplicativeDamageIncrease);
	}
	if (UpgradeData.AdditiveDamageIncrease)
	{
		ModiferText += FString::Printf(TEXT("Damage \n +%.3f"), UpgradeData.AdditiveDamageIncrease);
	}
	if (UpgradeData.bHasHomingProjectiles)
	{
		ModiferText += FString::Printf(TEXT("Homing Projectiles \n"));
	}
	ModiferTypeValueText->SetText(FText::FromString(ModiferText));
}
