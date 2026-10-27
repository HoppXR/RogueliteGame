
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MeleeWeaponInterface.generated.h"

UINTERFACE()
class UMeleeWeaponInterface : public UInterface
{
	GENERATED_BODY()
};


class ROGUELITEGAME_API IMeleeWeaponInterface
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Weapon")
	void Slash();
};
