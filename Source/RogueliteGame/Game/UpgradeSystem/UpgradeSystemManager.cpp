#include "UpgradeSystemManager.h"

#include "RogueliteGame/Game/CustomGameInstance.h"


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
	
	for (EUpgradeType UType : TEnumRange<EUpgradeType>())
	{
		AvailableUpgradeTypes.Add(UType);
	}

	
	
	
	//Testing Ability Generation
	//GenerateNewUpgrade();
	 
	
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
			return static_cast<ERarity>(i);
		}
		
	}
	return ERarity::Common;
	
}

bool AUpgradeSystemManager::GetModiferValue(ERarity Rarity, EUpgradeType Type, float &Modifier)
{
	if (UpgradeModifiers.FindModiferValues(Rarity, Type).Rarity == ERarity::None )
	{
		AvailableUpgradeTypes.Remove(Type);
		return false;
	}
	
	Modifier = FMath::RandRange(UpgradeModifiers.FindModiferValues(Rarity, Type).MinValue,UpgradeModifiers.FindModiferValues(Rarity, Type).MaxValue);
	
	if (Type == EUpgradeType::ProjectileCount || Type == EUpgradeType::MagazineSize)
	{
		Modifier = FMath::RoundToInt(Modifier);
		return true;
	}
	
	Modifier = FMath::RoundToFloat(Modifier * 1000 ) / 1000 ;
	return true;
}


void AUpgradeSystemManager::UpgradeGenerationLoop(bool& bSpawnedSucessfully, FUpgradeData& NewUpgradeData)
{
	while (!bSpawnedSucessfully)
	{
		ERarity Rarity = CheckRarity();
	
		EUpgradeType UpgradeType =  GetUpgradeType();

		float Modifier = 0.0f;
		bool bUseGeneratedValue =  GetModiferValue(Rarity,UpgradeType,Modifier );

	
		if (bUseGeneratedValue)
		{
			NewUpgradeData.ModValue = Modifier;
			NewUpgradeData.UpgradeType = UpgradeType;
			NewUpgradeData.Rarity = Rarity;
			RemoveFromAvailableUpgradeTypes(NewUpgradeData.UpgradeType);
			bSpawnedSucessfully = true;
		}
		else
		{
			GEngine -> AddOnScreenDebugMessage(-1, 199.0f, FColor::Black, "Dupe generated ");
		}
		if (Modifier == 0 && AvailableUpgradeTypes.Num() == 0)
		{
			GEngine->AddOnScreenDebugMessage(-1,100.0f, FColor::Red, TEXT("No Available Upgrades  found"));
			return;
		}
	}
	UpgradePool.Add(NewUpgradeData);
	bSpawnedSucessfully = false;
}

void AUpgradeSystemManager::GenerateNewUpgrade(int Count, TArray<EUpgradeType> RestrictedUpgradeTypes)
{
	bool bSpawnedSucessfully = false;
	FUpgradeData NewUpgradeData;
	
	
	for (auto UpgradeType : RestrictedUpgradeTypes)
	{
		AvailableUpgradeTypes.Remove(UpgradeType);
	}
	
	for (int i = 0; i < Count; i++)
	{
		UpgradeGenerationLoop(bSpawnedSucessfully, NewUpgradeData);
	}
	for (auto UpgradeType : RestrictedUpgradeTypes)
	{
		AvailableUpgradeTypes.Add(UpgradeType);
	}
}




EUpgradeType AUpgradeSystemManager::GetUpgradeType()
{
	if (AvailableUpgradeTypes.Num() == 0) return EUpgradeType::FlatDamage;
	int UpgradeChosen = FMath::RandRange(0, AvailableUpgradeTypes.Num() - 1);
	EUpgradeType UpgradeType = AvailableUpgradeTypes[UpgradeChosen];
	return UpgradeType;
}

void AUpgradeSystemManager::CheckSpawnedCount()
{
	for (auto Element : SpawnCountTracker )
	{
		GEngine-> AddOnScreenDebugMessage(-1, 199.0f, FColor::Black, FString::Printf(TEXT("Rarity %d got %i spawns"),Element.Key,Element.Value));
	}
}


void AUpgradeSystemManager::RemoveFromAvailableUpgradeTypes(EUpgradeType Type)
{
	AvailableUpgradeTypes.Remove(Type);
}

void AUpgradeSystemManager::ReturnToAvailableUpgradeTypes(EUpgradeType Type)
{
	AvailableUpgradeTypes.Add(Type);
}
