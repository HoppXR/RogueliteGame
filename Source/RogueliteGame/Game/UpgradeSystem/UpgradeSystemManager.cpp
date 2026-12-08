#include "UpgradeSystemManager.h"
#include "GameplayTagsManager.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


AUpgradeSystemManager::AUpgradeSystemManager()
{
	PrimaryActorTick.bCanEverTick = false;
	for (auto UpgradeType : UGameplayTagsManager::Get().RequestGameplayTagChildren(FGameplayTag::RequestGameplayTag(FName("Rarity"))))
	{
		WeightedRarities.Add(FWeightedRarities(UpgradeType, 0));
	}
	
}


void AUpgradeSystemManager::BeginPlay()
{
	Super::BeginPlay();
	for (auto WeightedRarity : WeightedRarities)
	{
		TotalWeight += WeightedRarity.Weight;
	}
	
	for (EPassiveUpgradeType UType : TEnumRange<EPassiveUpgradeType>())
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
		RandValue -= WeightedRarities[i].Weight;
		if (RandValue <= 0)
		{
			return static_cast<ERarity>(i);
		}
		
	}
	return ERarity::Common;
	
}

EPassiveUpgradeType AUpgradeSystemManager::GetUpgradeType()
{
	if (AvailableUpgradeTypes.Num() == 0) return EPassiveUpgradeType::AttackDamage;
	int UpgradeChosen = FMath::RandRange(0, AvailableUpgradeTypes.Num() - 1);
	EPassiveUpgradeType UpgradeType = AvailableUpgradeTypes[UpgradeChosen];
	return UpgradeType;
}



void AUpgradeSystemManager::UpgradeGenerationLoop(bool& bSpawnedSucessfully, FWeaponUpgradeData& NewUpgradeData)
{
	while (!bSpawnedSucessfully)
	{
		ERarity Rarity = CheckRarity();
	
		EPassiveUpgradeType UpgradeType =  GetUpgradeType();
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

void AUpgradeSystemManager::GenerateNewUpgrade(int Count, TArray<EPassiveUpgradeType> RestrictedUpgradeTypes)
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


void AUpgradeSystemManager::RemoveFromAvailableUpgradeTypes(EPassiveUpgradeType Type)
{
	if (AvailableUpgradeTypes.Num() == 0) return;
	AvailableUpgradeTypes.Remove(Type);
}

void AUpgradeSystemManager::ReturnToAvailableUpgradeTypes(EPassiveUpgradeType Type)
{
	AvailableUpgradeTypes.Add(Type);
}


