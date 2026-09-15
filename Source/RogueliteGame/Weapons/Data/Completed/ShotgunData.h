// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "ShotgunData.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UShotgunData : public URangedWeaponDataAsset
{
	GENERATED_BODY()
	
	UShotgunData()
	{
		WeaponType = EWeaponType::Primary;
		
		Damage = 5; 
		
		AttackSpeed = 0.8;
		
		MagSize = 5;
		
		ReserveAmmo = 25;
		
		ReloadTime = 3.0f;
		
		ShotsPerClick = 5; 
		
		WeaponSocket = "SpineSocket";
		
		MuzzleSocket = "MuzzleSocket";
		
		IndexVal = 1; 
	}
};
