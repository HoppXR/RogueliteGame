
#pragma once

#include "CoreMinimal.h"
#include "UpgradeSystemStruct.h"
#include "GameFramework/Actor.h"
#include "UpgradeSystemManager.generated.h"

UCLASS()
class ROGUELITEGAME_API AUpgradeSystemManager : public AActor
{
	GENERATED_BODY()

public:
	AUpgradeSystemManager();

protected:
	virtual void BeginPlay() override;

public:
	void CheckRarity();
	void GetModiferValue();
	FWeaponUpgradeData* GenerateNewUpgrade();

};
