// Fill out your copyright notice in the Description page of Project Settings.


#include "RangedWeaponComp.h"

#include "RogueliteGame/Weapons/Controller/WeaponFireController.h"
#include "RogueliteGame/Weapons/Controller/WeaponReloadController.h"
#include "RogueliteGame/Weapons/Data/RangedWeaponDataAsset.h"

// Sets default values
ARangedWeaponComp::ARangedWeaponComp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	FireController = CreateDefaultSubobject<UWeaponFireController>(TEXT("FireController"));
	ReloadController = CreateDefaultSubobject<UWeaponReloadController>(TEXT("ReloadController"));
}

// Called when the game starts or when spawned
void ARangedWeaponComp::BeginPlay()
{
	Super::BeginPlay();
	SetUpData();
}

// Called every frame
void ARangedWeaponComp::Tick(float DeltaTime)
{
}


void ARangedWeaponComp::SetUpData()
{
	CurAmmo = WeaponData->MagSize;
	CurMagSize = CurAmmo;
	CurDamage = WeaponData ->Damage;
	CurFireRate = WeaponData -> AttackSpeed;
	CurReserveAmmo = WeaponData ->ReserveAmmo;
	CurReloadTime = WeaponData ->ReloadTime;
	// Needs to be Name standardized
	CurBulletsPerShot = WeaponData -> ShotsPerClick;
}

void ARangedWeaponComp::Fire_Implementation()
{
	FireController->TriggerComponent();
}

void ARangedWeaponComp::Reload_Implementation()
{
	ReloadController->TriggerComponent();
}

