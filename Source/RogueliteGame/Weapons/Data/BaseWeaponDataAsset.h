// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "BaseWeaponDataAsset.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class ROGUELITEGAME_API UBaseWeaponDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	float Damage;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	float AttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	int IndexVal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Abilites")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;
};
