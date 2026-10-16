
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MeleeWeapon.generated.h"

UINTERFACE()
class UMeleeWeapon : public UInterface
{
	GENERATED_BODY()
};


class ROGUELITEGAME_API IMeleeWeapon
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Slash();
};
