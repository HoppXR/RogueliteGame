// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "Engine/DataAsset.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/WeaponAttributeSet.h"
#include "WeaponAbilityBase.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct  FEffects 
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	FGameplayAttribute Effect;	
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (UIMin = 0, UIMax = 100))
	int Modifer;
	FEffects() : Effect(nullptr), Modifer(0)
	{
	}
};
UCLASS()
class ROGUELITEGAME_API UWeaponAbilityBase : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FEffects> EffectsToModify ;
	
	
	
	UWeaponAbilityBase()
	{
	}
	
	
};
