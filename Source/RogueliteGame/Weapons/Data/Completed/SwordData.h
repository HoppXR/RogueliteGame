// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "RogueliteGame/Weapons/Data/Base/MeleeWeaponDataAsset.h"
#include "SwordData.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API USwordData : public UMeleeWeaponDataAsset
{
	GENERATED_BODY()
	
	USwordData()
	{
		WeaponType = EWeaponType::Melee;
		
		Damage = 10;
		
		AttackSpeed = 0.7f;
		
		WeaponSocket = "SpineSocket";
		
		IndexVal = 2;
	}
};
