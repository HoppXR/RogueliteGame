
#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UpgradeSystemStruct.generated.h"



UENUM(Blueprintable,BlueprintType)
enum class ERarity : uint8
{
	Common,
	Uncommon,
	Rare,
	Epic,
	Legendary,
	None UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(ERarity,ERarity::Legendary)

USTRUCT(Blueprintable,BlueprintType)
struct FWeightedRarities
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, Category= Rarity, meta=( Categories = "Rarity"))
	FGameplayTag RarityTag; 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Weight = 0;
	
};

USTRUCT(BlueprintType, Blueprintable)
struct FRarityModiferValues
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinValue = 0 ;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxValue = 0;
};

UENUM(Blueprintable,BlueprintType)
enum class EUpgradeType : uint8
{
	AttackDamage,
	AttackSpeed,
	ReloadSpeed,
	MagazineSize,
	ReserveAmmo,
	CritRate,
	CritDamage,
	UpgradeTypeCount UMETA(Hidden),
	None UMETA(Hidden)
};
ENUM_RANGE_BY_COUNT(EUpgradeType,EUpgradeType::UpgradeTypeCount)

USTRUCT(BlueprintType)
struct FWeaponUpgradeDataValues
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackDamageIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackSpeedIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ReloadSpeedIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MagazineSizeIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int ReserveAmmoIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CritRateIncrease = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CritDamageIncrease = 0;
	
	
	
	FWeaponUpgradeDataValues& operator +=(const FWeaponUpgradeDataValues& Modifiers)
	{
		AttackDamageIncrease += Modifiers.AttackDamageIncrease;
		AttackSpeedIncrease += Modifiers.AttackSpeedIncrease;
		ReloadSpeedIncrease += Modifiers.ReloadSpeedIncrease;
		MagazineSizeIncrease += Modifiers.MagazineSizeIncrease;
		ReserveAmmoIncrease += Modifiers.ReserveAmmoIncrease;
		CritRateIncrease += Modifiers.CritRateIncrease;
		CritDamageIncrease += Modifiers.CritDamageIncrease;

		return *this;
	}
};

USTRUCT(BlueprintType, Blueprintable)
struct FWeaponUpgradeData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EUpgradeType UpgradeType = EUpgradeType::AttackDamage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ERarity Rarity = ERarity::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FWeaponUpgradeDataValues WeaponUpgradeData{};
};

USTRUCT(BlueprintType, Blueprintable)
struct  FArrayFRarityModiferValues 
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<ERarity,FRarityModiferValues> RarityModiferValues =
	{
		{ERarity::Common, FRarityModiferValues(0, 0)},
		{ERarity::Uncommon, FRarityModiferValues(0, 0)},
		{ERarity::Rare, FRarityModiferValues(0, 0)},
		{ERarity::Epic, FRarityModiferValues(0, 0)},
		{ERarity::Legendary, FRarityModiferValues(0, 0)},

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
	
	bool FindModiferValues(ERarity Rarity,EUpgradeType Type,FWeaponUpgradeData&);
};








