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
	bool GainedLevel = CurWeaponExp >= ExpForNextLevel;
	if (GainedLevel)
	{
		WeaponLevel++;
	}
	return GainedLevel;
}

void ABaseWeaponComp::SetExpForCurrentLevel()
{
	ExpForNextLevel = CurLevelUpCurve.Eval(WeaponLevel, "");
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
}

void ABaseWeaponComp::OnExpGained(int ExpGained)
{
	CurWeaponExp += ExpGained;
	if (ExpForNextLevel > 0)
	{
		UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar(CurWeaponExp, ExpForNextLevel);
	}
	if (HasLeveled())
	{
		SetExpForCurrentLevel();
		FOnLevelGained.Broadcast();
	}
}
