
#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UpgradeSystemStruct.generated.h"


class UBaseWeaponDataAsset;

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
enum class EPassiveUpgradeType : uint8
{
	None UMETA(Hidden, DisplayName = "None") ,
	AttackDamage UMETA(DisplayName = "AttackDamage"),
	AttackSpeed UMETA(DisplayName = "AttackSpeed"),
	ReloadSpeed UMETA(DisplayName = "ReloadSpeed"),
	MagazineSize UMETA(DisplayName = "MagazineSize"),
	ReserveAmmo UMETA(DisplayName = "ReserveAmmo"),
	CritRate UMETA(DisplayName = "CritRate"),
	CritDamage UMETA(DisplayName = "CritDamage"),
	Count UMETA(Hidden,DisplayName = "Count"),
	
};
ENUM_RANGE_BY_FIRST_AND_LAST(EPassiveUpgradeType,1,7)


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
	EPassiveUpgradeType UpgradeType = EPassiveUpgradeType::AttackDamage;
	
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
struct FPassiveUpgradeModifiers
{
	GENERATED_BODY()
	
	FPassiveUpgradeModifiers()
	{
		for (EPassiveUpgradeType UType : TEnumRange<EPassiveUpgradeType>())
		{
			UpgradeTypeModiferValues.Add(UType, FArrayFRarityModiferValues());
		}
	}

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<EPassiveUpgradeType,FArrayFRarityModiferValues> UpgradeTypeModiferValues;
	
	bool FindModiferValues(ERarity Rarity,EPassiveUpgradeType Type,FWeaponUpgradeData&);
};



USTRUCT(BlueprintType, Blueprintable)
struct FActiveUpgradeData
{
	GENERATED_BODY()
	
	
};


USTRUCT(BlueprintType, Blueprintable)
struct FActiveUpgradeModifiers
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<UBaseWeaponDataAsset*, FActiveUpgradeData> ActiveUpgradeModifiers;
};







