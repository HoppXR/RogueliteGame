

#include "MeleeWeaponComp.h"

#include "RogueliteGame/Weapons/Controller/WeaponMeleeController.h"
#include "RogueliteGame/Weapons/Data/Base/MeleeWeaponDataAsset.h"


AMeleeWeaponComp::AMeleeWeaponComp()
{
	PrimaryActorTick.bCanEverTick = false;
	MeleeController = CreateDefaultSubobject<UWeaponMeleeController>(TEXT("MeleeController"));
}

void AMeleeWeaponComp::BeginPlay()
{
	Super::BeginPlay();
	
}

UAnimMontage* AMeleeWeaponComp::ReturnAnimMontage()
{
	AttackComboIndex++;
	if (AttackComboIndex == CurAttackMontages.Num())
	{
		AttackComboIndex = 0; 
	}
	
	return CurAttackMontages[AttackComboIndex];
}

void AMeleeWeaponComp::SetUpData()
{
	Super::SetUpData();
	MeleeWeaponData = Cast<UMeleeWeaponDataAsset>(WeaponData);
	CurAttackMontages = MeleeWeaponData->AttackMontages;
}

void AMeleeWeaponComp::Slash_Implementation()
{
	MeleeController->TriggerComponent();
}



