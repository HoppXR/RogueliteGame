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
	
	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_MagSizeModifer)
	FGameplayAttributeData MagSizeModifer;
	ATTRIBUTE_ACCESSORS_BASIC(UWeaponAttributeSet, MagSizeModifer)

	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_MaxReserveModifer)
	FGameplayAttributeData MaxReserveModifer;
	ATTRIBUTE_ACCESSORS_BASIC(UWeaponAttributeSet, MaxReserveModifer)

	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_DamageModifer)
	FGameplayAttributeData DamageModifer;
	
	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_ReloadModifer)
	FGameplayAttributeData ReloadModifer;
	
	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_FireRateModifer)
	FGameplayAttributeData ShotsPerClickModifer;
	
	UPROPERTY(BlueprintReadOnly, Category= "Attributes", ReplicatedUsing = OnRep_FireRateModifer)
	FGameplayAttributeData BulletSpreadModifer;
	
	UFUNCTION()
	void OnRep_FireRateModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, FireRateModifer, OldValue);
	}
	UFUNCTION()
	void OnRep_MagSizeModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, MagSizeModifer, OldValue);
	}
	
	UFUNCTION()
	void OnRep_MaxReserveModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, MaxReserveModifer , OldValue);
	}
	
	UFUNCTION()
	void OnRep_ReloadModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, ReloadModifer, OldValue);
	}
	
	UFUNCTION()
	void OnRep_ShotsPerClickModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, ShotsPerClickModifer, OldValue);
	}
	
	UFUNCTION()
	void OnRep_BulletSpreadModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, BulletSpreadModifer, OldValue);
	}
	UFUNCTION()
	void OnRep_DamageModifer(const FGameplayAttributeData& OldValue) const
	{
		GAMEPLAYATTRIBUTE_REPNOTIFY(UWeaponAttributeSet, DamageModifer, OldValue);
	}
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData)  override;

};

