
#pragma once

#include "CoreMinimal.h"
#include "UpgradeModifiers.h"
#include "UpgradeSystemStruct.h"
#include "GameFramework/Actor.h"
#include "UpgradeSystemManager.generated.h"


	
UCLASS()
class ROGUELITEGAME_API AUpgradeSystemManager : public AActor
{
	GENERATED_BODY()

public:
	AUpgradeSystemManager();
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	TMap<ERarity, int> WeightedRarities ;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	FUpgradeModifiers UpgradeModifiers; 
	
	UPROPERTY()
	TArray<float> UpgradePool;
	
protected:
	virtual void BeginPlay() override;

private:
	int TotalWeight;

	TMap<ERarity, int> SpawnCountTracker;
	
	
public:
	ERarity CheckRarity();
	void GetModiferValue(ERarity Rarity, EUpgradeType Type, float &Modifier);
	FWeaponUpgradeData* GenerateNewUpgrade();
	EUpgradeType GetUpgradeType();
	
	void CheckSpawnedCount();
	

};
