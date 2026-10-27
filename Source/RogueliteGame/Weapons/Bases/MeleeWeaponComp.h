// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseWeaponComp.h"
#include "RogueliteGame/Interfaces/MeleeWeaponInterface.h"
#include "MeleeWeaponComp.generated.h"

class UWeaponMeleeController;
class UMeleeWeaponDataAsset;

UCLASS()
class ROGUELITEGAME_API AMeleeWeaponComp : public ABaseWeaponComp, public IMeleeWeaponInterface
{
	GENERATED_BODY()

public:
	AMeleeWeaponComp();
	
	UPROPERTY(BlueprintReadOnly)
	UMeleeWeaponDataAsset* MeleeWeaponData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UAnimMontage*> CurAttackMontages;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UWeaponMeleeController* MeleeController;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	int AttackComboIndex; 
	
	virtual void SetUpData() override;
	
	UFUNCTION()
	virtual void Slash_Implementation() override;
	
	UFUNCTION(BlueprintCallable)
	UAnimMontage* ReturnAnimMontage(); 

protected:
	
	virtual void BeginPlay() override;
	
};
