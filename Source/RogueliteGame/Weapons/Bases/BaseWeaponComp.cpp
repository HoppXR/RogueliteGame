

#include "BaseWeaponComp.h"

#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Controller/WeaponController.h"


ABaseWeaponComp::ABaseWeaponComp()
{
	PrimaryActorTick.bCanEverTick = false;
	CurWeaponTempMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TempWeaponMesh"));
	CurWeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(CurWeaponTempMesh);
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
		TArray<UWeaponController*> Controllers;
		GetComponents(Controllers);
		for (APlayerCharacterBase* PlayerBase = Cast<APlayerCharacterBase>(CurWeaponOwner); UWeaponController* Controller :
		     Controllers)
		{
			Controller->SetUpController(PlayerBase, CurWeaponMesh);
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Blue, "Weapon owner inval");
	}
}

void ABaseWeaponComp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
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
	CurWeaponType = WeaponData -> WeaponType;
	CurDamage = WeaponData ->Damage;
	CurAttackRate = WeaponData -> AttackSpeed;
}

void ABaseWeaponComp::OnExpGained(int ExpGained)
{
	CurWeaponExp = ExpGained += CurWeaponExp;
	if (HasLeveled())
	{
		SetExpForCurrentLevel();
		FOnLevelGained.Broadcast();
	}
}
