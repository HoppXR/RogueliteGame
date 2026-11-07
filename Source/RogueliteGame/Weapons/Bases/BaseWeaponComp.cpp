#include "BaseWeaponComp.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Controller/WeaponController.h"

ABaseWeaponComp::ABaseWeaponComp()
{
	PrimaryActorTick.bCanEverTick = false;
	
	WeaponTempMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TempWeaponMesh"));
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponTempMesh);
}

void ABaseWeaponComp::BeginPlay()
{
	Super::BeginPlay();

	FOnExpGained.AddUniqueDynamic(this, &ABaseWeaponComp::OnExpGained);
	SetUpData();
	SetExpForCurrentLevel();

	if (APlayerCharacterBase* MainPlayer = UCustomGameInstance::GetMainPlayer())
	{
		CurWeaponOwner = MainPlayer;
	}

	if (CurWeaponOwner)
	{
		TArray<UWeaponController*> WeaponControllers;
		GetComponents(WeaponControllers);
		for (APlayerCharacterBase* PlayerBase = Cast<APlayerCharacterBase>(CurWeaponOwner); UWeaponController* WeaponController :
		     WeaponControllers)
		{
			WeaponController->SetUpController(PlayerBase, WeaponMesh);
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Blue, "Weapon owner invalid");
	}
}

bool ABaseWeaponComp::HasLeveled()
{
	bool GainedLevel = CurWeaponExp >= CurExpForNextLevel;
	if (GainedLevel)
	{
		CurWeaponLevel++;
	}
	return GainedLevel;
}

void ABaseWeaponComp::SetExpForCurrentLevel()
{
	PreviousWeaponExp = CurExpForNextLevel;
	CurExpForNextLevel = CurLevelUpCurve.Eval(CurWeaponLevel, "");
}

void ABaseWeaponComp::SetUpData()
{
	CurWeaponType = WeaponData->WeaponType;
	CurDamage = WeaponData->Damage;
	CurAttackRate = WeaponData->AttackSpeed;
	CurWeaponName = WeaponData->WeaponName;
	CurWeaponSocket = WeaponData->WeaponSocket;
	CurRestrictedUpgradeTypes = WeaponData -> RestrictedUpgradeTypes;
	CurLevelUpCurve = WeaponData->LevelUpCurve;
	CurWeaponLevel = 1;
}

void ABaseWeaponComp::OnExpGained(int ExpGained)
{
	CurWeaponExp += ExpGained;
	if (CurExpForNextLevel > 0)
	{
		UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar(CurWeaponExp, CurExpForNextLevel);
	}
	if (HasLeveled())
	{
		SetExpForCurrentLevel();
		FOnLevelGained.Broadcast();
		if (CurWeaponExp / CurExpForNextLevel == 1)
		{
			UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar(0, CurExpForNextLevel);
			return;
		}
		UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar(CurWeaponExp, CurExpForNextLevel);

	}
}
