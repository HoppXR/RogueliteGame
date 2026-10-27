
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "RogueliteGame/Interfaces/RangedWeaponInterface.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "UpgradeComponent.generated.h"


class ABaseWeaponComp;

UCLASS(Blueprintable, BlueprintType)
class ROGUELITEGAME_API UUpgradeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UUpgradeComponent();
	
	
protected:
	
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category= "Calculation")
	void ApplyModifiers(FWeaponUpgradeData UpgradeData, ABaseWeaponComp* CurWeapon);
	
	UFUNCTION(BlueprintCallable, Category= "Calculation")
	void CalculateUpgradeModifiers(FWeaponUpgradeDataValues CurWeaponUpgradeData,ABaseWeaponComp* CurWeapon);

};
