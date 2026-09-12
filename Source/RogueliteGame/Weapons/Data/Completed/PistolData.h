
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "PistolData.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UPistolData : public URangedWeaponDataAsset
{
	GENERATED_BODY()
	
	UPistolData()
	{
		WeaponType = EWeaponType::Secondary;
		
		Damage = 10;
		
		AttackSpeed = 0.9f;
		
		MagSize = 17;
		
		ReserveAmmo = 51; 
		
		ReloadTime = 1.0f;
		
		ShotsPerClick = 1; 
		
		WeaponSocket = "SpineSocket";
		
		MuzzleSocket = "MuzzleSocket";
		
		IndexVal = 0;

	}
};
