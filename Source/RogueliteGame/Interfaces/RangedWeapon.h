// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RangedWeapon.generated.h"

// This class does not need to be modified.
UINTERFACE()
class URangedWeapon : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ROGUELITEGAME_API IRangedWeapon
{
	GENERATED_BODY()
	
public:
	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Fire()  ;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Reload()  ;
};
