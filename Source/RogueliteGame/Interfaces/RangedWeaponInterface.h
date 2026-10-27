
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RangedWeaponInterface.generated.h"

class URangedWeaponDataAsset;

UINTERFACE()
class URangedWeaponInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ROGUELITEGAME_API IRangedWeaponInterface
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Fire();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Reload();
	

	
	
};
