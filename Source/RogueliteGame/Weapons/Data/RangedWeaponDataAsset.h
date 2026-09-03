// Fill out your copyright notice in the Description page of Project Settings.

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
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapons")
	int MagSize;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapons")
	int ReserveAmmo;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapons")
	float ReloadTime;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapons")
	int ShotsPerClick;
};
