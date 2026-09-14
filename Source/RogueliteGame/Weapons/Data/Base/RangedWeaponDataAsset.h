
#pragma once

#include "CoreMinimal.h"
#include "BaseWeaponDataAsset.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RangedWeaponDataAsset.generated.h"

/**
 * 
 */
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
	
	//Socket to get location of end of name (cur default is MuzzleSocket)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
	FName MuzzleSocket;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<APooledActor> NormalBullet;
};
