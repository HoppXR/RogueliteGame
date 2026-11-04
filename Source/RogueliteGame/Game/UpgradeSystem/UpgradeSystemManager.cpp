#include "UpgradeSystemManager.h"

#include "VREditorMode.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "UObject/PropertyIterator.h"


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

EUpgradeType AUpgradeSystemManager::GetUpgradeType()
{
	if (AvailableUpgradeTypes.Num() == 0) return EUpgradeType::AttackDamage;
	int UpgradeChosen = FMath::RandRange(0, AvailableUpgradeTypes.Num() - 1);
	EUpgradeType UpgradeType = AvailableUpgradeTypes[UpgradeChosen];
	return UpgradeType;
}



void AUpgradeSystemManager::UpgradeGenerationLoop(bool& bSpawnedSucessfully, FWeaponUpgradeData& NewUpgradeData)
{
	while (!bSpawnedSucessfully)
	{
		ERarity Rarity = CheckRarity();
	
		EUpgradeType UpgradeType =  GetUpgradeType();
		 ;
		bool bUseGeneratedValue =  UpgradeModifiers.FindModiferValues(Rarity,UpgradeType,GeneratedUpgradeData);
	
		if (bUseGeneratedValue)
		{
			NewUpgradeData = GeneratedUpgradeData;
			RemoveFromAvailableUpgradeTypes(UpgradeType);
			bSpawnedSucessfully = true;
		}
		else
		{
			GEngine -> AddOnScreenDebugMessage(-1, 199.0f, FColor::Black, "Dupe generated ");
			RemoveFromAvailableUpgradeTypes(UpgradeType);
		}
		if (AvailableUpgradeTypes.Num() == 0 && !bSpawnedSucessfully)
		{
			GEngine->AddOnScreenDebugMessage(-1,100.0f, FColor::Red, TEXT("No Available Upgrades  found, Generating Dupe"));
			AvailableUpgradeTypes.Add(UpgradePool[0].UpgradeType);	
		} 
		    
		
	}
	UpgradePool.Add(NewUpgradeData);
	bSpawnedSucessfully = false;
}

void AUpgradeSystemManager::GenerateNewUpgrade(int Count, TArray<EUpgradeType> RestrictedUpgradeTypes)
{
	bool bSpawnedSucessfully = false;
	FWeaponUpgradeData NewUpgradeData;
	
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

void AUpgradeSystemManager::CheckSpawnedCount()
{
	for (auto Element : SpawnCountTracker )
	{
		GEngine-> AddOnScreenDebugMessage(-1, 199.0f, FColor::Black, FString::Printf(TEXT("Rarity %d got %i spawns"),Element.Key,Element.Value));
	}
}


void AUpgradeSystemManager::RemoveFromAvailableUpgradeTypes(EUpgradeType Type)
{
	if (AvailableUpgradeTypes.Num() == 0) return;
	AvailableUpgradeTypes.Remove(Type);
}

void AUpgradeSystemManager::ReturnToAvailableUpgradeTypes(EUpgradeType Type)
{
	AvailableUpgradeTypes.Add(Type);
}

void AUpgradeSystemManager::Test(FWeaponUpgradeData NewUpgradeData)
{
	
}
