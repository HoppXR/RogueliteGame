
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
	TArray<FWeightedRarities> WeightedRarities;
	
	UPROPERTY(EditDefaultsOnly)
	FPassiveUpgradeModifiers UpgradeModifiers; 
	
	UPROPERTY(EditDefaultsOnly)
	FActiveUpgradeModifiers ActiveUpgradeModifiers;
	
	UPROPERTY(BlueprintReadOnly)
	TArray<EPassiveUpgradeType> AvailableUpgradeTypes;
	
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

public:
	UFUNCTION()
	ERarity CheckRarity();
	
	
	UFUNCTION()
	void UpgradeGenerationLoop(bool& bSpawnedSucessfully, FWeaponUpgradeData& NewUpgradeData);

	UFUNCTION(BlueprintCallable)
	void GenerateNewUpgrade(int Count, TArray<EPassiveUpgradeType> RestrictedUpgradeTypes);
	
	UFUNCTION(BlueprintCallable)
	EPassiveUpgradeType GetUpgradeType();
	
	UFUNCTION(BlueprintCallable)
	void RemoveFromAvailableUpgradeTypes(EPassiveUpgradeType Type);
	
	UFUNCTION(BlueprintCallable)
	void ReturnToAvailableUpgradeTypes(EPassiveUpgradeType Type);
	
};
