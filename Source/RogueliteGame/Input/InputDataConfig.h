
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InputDataConfig.generated.h"

class UInputAction;
/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UInputDataConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Move;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Look;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Dash;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Interact;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* EquipWeapon;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Reload;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Attack;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* Pause;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputAction* DisplayStats;
};
