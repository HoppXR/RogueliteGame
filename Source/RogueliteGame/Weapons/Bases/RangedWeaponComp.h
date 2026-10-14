#pragma once

#include "RogueliteGame/Interfaces/RangedWeapon.h"
#include "CoreMinimal.h"
#include "BaseWeaponComp.h"
#include "RogueliteGame/Game/PooledActor.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "RangedWeaponComp.generated.h"

class UWeaponFireController;
class UWeaponReloadController;

UCLASS()
class ROGUELITEGAME_API ARangedWeaponComp : public ABaseWeaponComp , public IRangedWeapon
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
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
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
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int CurMagSize;
	
	UPROPERTY(BlueprintReadOnly)
	int RemainingAmmo;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<APooledActor> CurNormalBullet;

	virtual void Tick(float DeltaTime) override;
	
	virtual void SetUpData() override;
	
	UFUNCTION()
	virtual void Fire_Implementation() override;
	
	UFUNCTION()
	virtual void Reload_Implementation() override;
	
	UFUNCTION()
	virtual URangedWeaponDataAsset* GetWeaponData_Implementation() override;
	
	UFUNCTION()
	void SpendAmmo();
};
