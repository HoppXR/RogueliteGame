// Fill out your copyright notice in the Description page of Project Settings.

#include "WeaponAttributeSet.h"

#include "CoreMinimal.h"
#include "GameplayEffectExtension.h"
#include "GameplayEffectTypes.h"
#include "Net/UnrealNetwork.h"


UWeaponAttributeSet::UWeaponAttributeSet()
{
	FireRateModifer = 0; 
}


void UWeaponAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(UWeaponAttributeSet, FireRateModifer, COND_None, REPNOTIFY_Always);
}


void UWeaponAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData)
{
	Super::PostGameplayEffectExecute(EffectData);
	if (EffectData.EvaluatedData.Attribute == GetFireRateModiferAttribute())
	{
		SetFireRateModifer(GetFireRateModifer());
	}
}
