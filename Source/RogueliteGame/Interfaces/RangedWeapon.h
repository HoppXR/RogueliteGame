
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RangedWeapon.generated.h"

class URangedWeaponDataAsset;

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

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Fire();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Reload();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	URangedWeaponDataAsset* GetWeaponData();
	
	
};
