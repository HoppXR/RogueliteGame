#include "RangedWeaponComp.h"

#include "RogueliteGame/Weapons/Controller/WeaponFireController.h"
#include "RogueliteGame/Weapons/Controller/WeaponReloadController.h"

ARangedWeaponComp::ARangedWeaponComp()
{
	PrimaryActorTick.bCanEverTick = false;
	FireController = CreateDefaultSubobject<UWeaponFireController>(TEXT("FireController"));
	ReloadController = CreateDefaultSubobject<UWeaponReloadController>(TEXT("ReloadController"));
}

void ARangedWeaponComp::BeginPlay()
{
	Super::BeginPlay();
}

void ARangedWeaponComp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ARangedWeaponComp::SetUpData()
{
	Super::SetUpData();
	RangedWeaponData = Cast<URangedWeaponDataAsset>(WeaponData);
	CurAmmo = RangedWeaponData->MagSize;
	CurMagSize = CurAmmo;
	CurReserveAmmo = RangedWeaponData->ReserveAmmo;
	MaxReserveAmmo = CurReserveAmmo;
	CurReloadTime = RangedWeaponData->ReloadTime;
	CurShotsPerClick = RangedWeaponData->ShotsPerClick;
	CurNormalBullet = RangedWeaponData->NormalBullet;
	CurXSpreadValues = RangedWeaponData->XSpreadValues;
	CurYSpreadValues = RangedWeaponData->YSpreadValues;
}

void ARangedWeaponComp::Fire_Implementation()
{
	FireController->TriggerComponent();
}

void ARangedWeaponComp::Reload_Implementation()
{
	if (CurAmmo >= CurMagSize) return;
	ReloadController->TriggerComponent();
}

void ARangedWeaponComp::SpendAmmo()
{
	 CurAmmo--; 
	APlayerCharacterBase* PlayerCharacter = Cast<APlayerCharacterBase>(CurWeaponOwner); 
	PlayerCharacter->UpdateAmmo.Broadcast(RangedWeaponData->bHasInfiniteReserves,CurAmmo, CurReserveAmmo);
}

