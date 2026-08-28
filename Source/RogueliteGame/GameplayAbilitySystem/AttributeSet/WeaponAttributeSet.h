// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "WeaponAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UWeaponAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
	UWeaponAttributeSet();
	
	
public:	
	
	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_FireRateModifer)
	FGameplayAttributeData FireRateModifer;
	ATTRIBUTE_ACCESSORS_BASIC(UWeaponAttributeSet, FireRateModifer)
	
	
	UFUNCTION()
	void OnRep_FireRateModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, FireRateModifer, OldValue);
	}
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData)  override;

};

