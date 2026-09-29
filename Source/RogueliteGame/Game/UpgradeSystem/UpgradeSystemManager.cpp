#include "UpgradeSystemManager.h"


AUpgradeSystemManager::AUpgradeSystemManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AUpgradeSystemManager::BeginPlay()
{
	Super::BeginPlay();
	for (TTuple WeightedRarity : WeightedRarities)
	{
		TotalWeight += WeightedRarity.Value;
	}

	//Testing Rarity Checks
	// for (int i = 0; i < 100; ++i)
	// {
	// 	CheckRarity();
	// }
	//
	// CheckSpawnedCount();
	

}

ERarity AUpgradeSystemManager::CheckRarity()
{
	int RandValue = FMath::RandRange(0, TotalWeight);

	for (int i = 0; i < WeightedRarities.Num(); i++)
	{
		RandValue -= WeightedRarities[static_cast<ERarity>(i)];
		if (RandValue <= 0)
		{
			SpawnCountTracker.Add( static_cast<ERarity>(i),WeightedRarities[static_cast<ERarity>(i)]++);
			return static_cast<ERarity>(i);
		}
		
	}
	SpawnCountTracker.Add(ERarity::Common,WeightedRarities[ERarity::Common]++ );
	return ERarity::Common;
	
}

void AUpgradeSystemManager::GetModiferValue(ERarity Rarity, EUpgradeType Type, float &Modifier)
{
	
	Modifier = FMath::RandRange(UpgradeModifiers.FindModiferValues(Rarity, Type).MinValue,UpgradeModifiers.FindModiferValues(Rarity, Type).MaxValue);
}


FWeaponUpgradeData* AUpgradeSystemManager::GenerateNewUpgrade()
{
	FWeaponUpgradeData* UpgradeToReturn = nullptr;

	ERarity Rarity = CheckRarity();
	
	EUpgradeType UpgradeType =  GetUpgradeType();

	float Modifier = 0.0f;
    GetModiferValue(Rarity,UpgradeType,Modifier );

	switch (UpgradeType)
	{
	case EUpgradeType::FlatDamage:
		UpgradeToReturn->AdditiveDamageIncrease += Modifier;
		break;
	case EUpgradeType::MultiplicativeDamage:
		UpgradeToReturn->MultiplicativeDamageIncrease += Modifier;
		break;
	case EUpgradeType::AttackSpeed:
		UpgradeToReturn->AttackSpeedIncrease += Modifier;
		break;
	case EUpgradeType::ProjectileCount:
		UpgradeToReturn->ProjectileCountModifer += Modifier;
		break;
	case EUpgradeType::MagazineSize:
		UpgradeToReturn->MagazineSizeIncrease += Modifier;
		break;
	case EUpgradeType::ReserveAmmo:
		break;
	case EUpgradeType::HomingProjectiles:
		break;
	}
	

	
	return UpgradeToReturn;
}

EUpgradeType AUpgradeSystemManager::GetUpgradeType()
{
	int UpgradeChosen = FMath::RandRange(0, static_cast<int>(EUpgradeType::UpgradeTypeCount));
	EUpgradeType UpgradeType = static_cast<EUpgradeType>(UpgradeChosen);
	return UpgradeType;
}

void AUpgradeSystemManager::CheckSpawnedCount()
{
	for (auto Element : SpawnCountTracker )
	{
		GEngine-> AddOnScreenDebugMessage(-1, 199.0f, FColor::Black, FString::Printf(TEXT("Rarity %d got %i spawns"),Element.Key,Element.Value));

	}
}
