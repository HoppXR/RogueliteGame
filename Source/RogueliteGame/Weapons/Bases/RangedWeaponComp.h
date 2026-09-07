// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "RogueliteGame/Interfaces/RangedWeapon.h"
#include "CoreMinimal.h"
#include "BaseWeaponComp.h"
#include "RangedWeaponComp.generated.h"


class URangedWeaponDataAsset;
class UWeaponFireController;
class UWeaponReloadController;
class UWeaponController;
class UCustomGameInstance;

UCLASS()
class ROGUELITEGAME_API ARangedWeaponComp : public ABaseWeaponComp , public IRangedWeapon
{
	GENERATED_BODY()


	

public:
	// Sets default values for this actor's properties
	ARangedWeaponComp();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
	FName MuzzleSocket;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WeaponController")
	UWeaponReloadController* ReloadController;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WeaponController")
	UWeaponFireController* FireController;
	
	// Leave as EditAnywhere until DataBase in Custom Game Instance is created
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	URangedWeaponDataAsset* WeaponData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int CurAmmo;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	int CurReserveAmmo;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int CurMagSize;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int CurBulletsPerShot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurFireRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurReloadTime;
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category = "Setup")
	void SetUpData();
	
	virtual void Fire_Implementation() override;
	
	virtual void Reload_Implementation() override;

};
