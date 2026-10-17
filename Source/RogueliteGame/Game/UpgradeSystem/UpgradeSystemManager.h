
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
	
	UPROPERTY(EditDefaultsOnly)
	FUpgradeModifiers UpgradeModifiers; 
	
	UPROPERTY(BlueprintReadOnly)
	TArray<EUpgradeType> AvailableUpgradeTypes;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<FUpgradeData> UpgradePool;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	int DefaultUpgradeCardsToGenerate;

	
protected:
	virtual void BeginPlay() override;

private:
	int TotalWeight;

	TMap<ERarity, int> SpawnCountTracker;
	
public:
	UFUNCTION()
	ERarity CheckRarity();
	
	UFUNCTION()
	bool GetModiferValue(ERarity Rarity, EUpgradeType Type, float &Modifier);
	
	UFUNCTION()
	void UpgradeGenerationLoop(bool& bSpawnedSucessfully, FUpgradeData& NewUpgradeData);

	UFUNCTION(BlueprintCallable)
	void GenerateNewUpgrade(int Count, TArray<EUpgradeType> RestrictedUpgradeTypes);
	
	UFUNCTION(BlueprintCallable)
	EUpgradeType GetUpgradeType();
	
	UFUNCTION()
	void CheckSpawnedCount();
	
	UFUNCTION(BlueprintCallable)
	void RemoveFromAvailableUpgradeTypes(EUpgradeType Type);
	
	UFUNCTION(BlueprintCallable)
	void ReturnToAvailableUpgradeTypes(EUpgradeType Type);
};
