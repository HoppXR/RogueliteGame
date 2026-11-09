#pragma once

#include "RogueliteGame/Interfaces/RangedWeaponInterface.h"
#include "CoreMinimal.h"
#include "BaseWeaponComp.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "RangedWeaponComp.generated.h"

class UWeaponFireController;
class UWeaponReloadController;

UCLASS()
class ROGUELITEGAME_API ARangedWeaponComp : public ABaseWeaponComp , public IRangedWeaponInterface
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
public:
	ARangedWeaponComp();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ranged Weapon")
	FName MuzzleSocket;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WeaponController")
	UWeaponReloadController* ReloadController;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WeaponController")
	UWeaponFireController* FireController;
	
	UPROPERTY(BlueprintReadOnly)
	URangedWeaponDataAsset* RangedWeaponData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurReloadTime;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int CurShotsPerClick;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FMinMaxValues CurXSpreadValues;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FMinMaxValues CurYSpreadValues;
	
	UPROPERTY(BlueprintReadWrite)
	int CurAmmo;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int CurReserveAmmo;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int MaxReserveAmmo;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int CurMagSize;
	
	UPROPERTY(BlueprintReadOnly)
	int RemainingAmmo;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Sounds")
	USoundWave* FireSound;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<APooledActor> CurNormalBullet;

	virtual void Tick(float DeltaTime) override;
	
	virtual void SetUpData() override;
	
	UFUNCTION()
	virtual void Fire_Implementation() override;
	
	UFUNCTION()
	virtual void Reload_Implementation() override;
	
	
	UFUNCTION()
	void SpendAmmo();
};
