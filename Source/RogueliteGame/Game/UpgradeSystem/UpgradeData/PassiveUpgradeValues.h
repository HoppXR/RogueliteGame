// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "PassiveUpgradeValues.generated.h"


/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UPassiveUpgradeValues : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPassiveUpgradeValues();
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<EPassiveUpgradeType,FArrayFRarityModiferValues> UpgradeTypeModiferValues;
	
};
