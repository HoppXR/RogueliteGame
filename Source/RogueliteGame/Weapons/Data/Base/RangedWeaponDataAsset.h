
#pragma once

#include "CoreMinimal.h"
#include "BaseWeaponDataAsset.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "RangedWeaponDataAsset.generated.h"
/**
 * 
 */

class APooledActor;

USTRUCT(BlueprintType)
struct FMinMaxValues
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	float Min = 0;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	float Max = 0;
};


UCLASS()
class ROGUELITEGAME_API URangedWeaponDataAsset : public UBaseWeaponDataAsset
{
	GENERATED_BODY()
	
public:
	
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data")
	int MagSize;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data")
	int ReserveAmmo;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data")
	float ReloadTime;
	
	//Amount of shots fired per click 
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data")
	int ShotsPerClick;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ranged Weapon Data")
	bool bHasInfiniteReserves;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data", meta=(UIMax = 10.0f , UIMin = -10.0f))
	FMinMaxValues XSpreadValues;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Ranged Weapon Data", meta=(UIMax = 10.0f , UIMin = -10.0f))
	FMinMaxValues YSpreadValues;
	
	//Socket to get location of end of name (cur default is MuzzleSocket)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ranged Weapon Data")
	FName MuzzleSocket;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ranged Weapon Data")
	TSubclassOf<APooledActor> NormalBullet;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Sounds")
	USoundWave* FireSound;

};
