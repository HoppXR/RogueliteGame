
#pragma once

#include "CoreMinimal.h"
#include "UpgradeSystemStruct.generated.h"



UENUM(Blueprintable,BlueprintType)
enum class ERarity : uint8
{
	Common,
	Uncommon,
	Rare,
	Epic,
	Legendary,
	None
};
ENUM_RANGE_BY_COUNT(ERarity,ERarity::Legendary)

USTRUCT(Blueprintable,BlueprintType)
struct FWeightedRarities
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERarity Rarity = ERarity::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Weight = 0;
	
};

USTRUCT(BlueprintType, Blueprintable)
struct FRarityModiferValues
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERarity Rarity = ERarity::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinValue = 0 ;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxValue = 0;
};


UENUM(Blueprintable,BlueprintType)
enum class EUpgradeType : uint8
{
	FlatDamage,
	MultiplicativeDamage,
	AttackSpeed,
	ProjectileCount,
	MagazineSize,
	ReserveAmmo, 
	HomingProjectiles,
	UpgradeTypeCount UMETA(Hidden),
	None UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EUpgradeType,EUpgradeType::UpgradeTypeCount)

USTRUCT(BlueprintType)
struct FWeaponUpgradeData
{
	GENERATED_BODY()
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AdditiveDamageIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MultiplicativeDamageIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeedIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ProjectileCountModifer = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MagazineSizeIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasHomingProjectiles = false;
};



USTRUCT(BlueprintType, Blueprintable)
struct FUpgradeData
{
	GENERATED_BODY()

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EUpgradeType UpgradeType = EUpgradeType::FlatDamage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERarity Rarity = ERarity::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ModValue = 0;
	
	
};







