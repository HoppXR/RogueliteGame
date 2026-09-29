// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UpgradeSystemStruct.h"
#include "UObject/Class.h"
#include "UpgradeModifiers.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType, Blueprintable)
struct  FArrayFRarityModiferValues 
{
	GENERATED_BODY()
	FArrayFRarityModiferValues();
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(TitleProperty ="Rarity"))
	TArray<FRarityModiferValues> ModiferValues =  
	{
		FRarityModiferValues(ERarity::Common, 0 ,0),
		FRarityModiferValues(ERarity::Uncommon, 0 ,0),
		FRarityModiferValues(ERarity::Rare, 0 ,0),
		FRarityModiferValues(ERarity::Epic, 0 ,0),
		FRarityModiferValues(ERarity::Legendary, 0 ,0),
	
	};
	
};

USTRUCT(BlueprintType, Blueprintable)

struct FUpgradeModifiers
{
	GENERATED_BODY()
	
	FUpgradeModifiers()
	{
		for (EUpgradeType UType : TEnumRange<EUpgradeType>())
		{
			UpgradeTypeModiferValues.Add(UType, FArrayFRarityModiferValues());
		}
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<EUpgradeType,FArrayFRarityModiferValues> UpgradeTypeModiferValues;
	
	FRarityModiferValues FindModiferValues(ERarity Rarity,EUpgradeType Type);
	
};

	


