

#include "UpgradeSystemManager.h"


AUpgradeSystemManager::AUpgradeSystemManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AUpgradeSystemManager::BeginPlay()
{
	Super::BeginPlay();
}

void AUpgradeSystemManager::CheckRarity()
{
	
}

void AUpgradeSystemManager::GetModiferValue()
{
}

FWeaponUpgradeData* AUpgradeSystemManager::GenerateNewUpgrade()
{
	FWeaponUpgradeData* UpgradeToReturn = nullptr;
	
	CheckRarity();
	
	GetModiferValue();
	
	int UpgradeChosen = FMath::RandRange(0, Count);

	EUpgradeType UpgradeType = static_cast<EUpgradeType>(UpgradeChosen);
	
	switch (UpgradeType) {
	
	case FlatDamage:
		
		break;
	case MultiplicativeDamage:
		
		break;
	case AttackSpeed:
		
		break;
	case ProjectileCount:
		
		break;
	case MagazineSize:
		
		break;
	case ReserveAmmo:
		
		break;
	case HomingProjectiles:
		
		break;
	default: 
		
		;
	}
	
	return UpgradeToReturn;
}


