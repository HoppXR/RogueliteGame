// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UpgradeSystemStruct.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FWeaponUpgradeData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AdditiveDamageIncrease;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MultiplicativeDamageIncrease;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeedIncrease;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ProjectileCountModifer;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MagazineSizeIncrease;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasHomingProjectiles;
};



UENUM()
enum EUpgradeType
{
	FlatDamage,
	MultiplicativeDamage,
	AttackSpeed,
	ProjectileCount,
	MagazineSize,
	ReserveAmmo, 
	HomingProjectiles,
	Count UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EUpgradeType,EUpgradeType::Count)



