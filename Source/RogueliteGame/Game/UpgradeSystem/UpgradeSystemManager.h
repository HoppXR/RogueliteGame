
#pragma once

#include "CoreMinimal.h"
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
	TArray<FWeaponUpgradeData> UpgradePool;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	int DefaultUpgradeCardsToGenerate;
	
	UPROPERTY(BlueprintReadOnly)
	FWeaponUpgradeData GeneratedUpgradeData;

protected:
	virtual void BeginPlay() override;

private:
	int TotalWeight;

	TMap<ERarity, int> SpawnCountTracker;
	
public:
	UFUNCTION()
	ERarity CheckRarity();
	
	
	UFUNCTION()
	void UpgradeGenerationLoop(bool& bSpawnedSucessfully, FWeaponUpgradeData& NewUpgradeData);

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
	
	UFUNCTION(BlueprintCallable)
	void Test(FWeaponUpgradeData NewUpgradeData);
};
