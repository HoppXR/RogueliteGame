
#pragma once

#include "CoreMinimal.h"
#include "BaseWeaponDataAsset.h"
#include "MeleeWeaponDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UMeleeWeaponDataAsset : public UBaseWeaponDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UAnimMontage*> AttackMontages;
	
};
