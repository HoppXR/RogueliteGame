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
	CurCritRate = WeaponData->CritRate; 
	CurCritDamage = WeaponData ->CritDamage;
	CurWeaponLevel = 1;
}

float ABaseWeaponComp::CheckForCrit()
{
	if (CurCritRate <= 0.0f) return CurDamage;
	float TempDamageVal = FMath::RandRange(0.0f,100.0f);
	if (TempDamageVal < CurCritRate)
	{
		TempDamageVal = CurDamage * CurCritDamage;
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Yellow, FString::Printf(TEXT("%f"), TempDamageVal));
		return TempDamageVal;
	}
	return CurDamage;
}

void ABaseWeaponComp::OnExpGained(int ExpGained)
{
	CurWeaponExp += ExpGained;
	if (CurExpForNextLevel > 0)
	{
		UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar.Broadcast(CurWeaponExp, CurExpForNextLevel);
	}
	if (HasLeveled())
	{
		SetExpForCurrentLevel();
		FOnLevelGained.Broadcast();
		if (CurWeaponExp / CurExpForNextLevel == 1)
		{
			UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar.Broadcast(0, CurExpForNextLevel);
			return;
		}
		UCustomGameInstance::GetMainPlayer()->UILink-> UpdateExpBar.Broadcast(CurWeaponExp, CurExpForNextLevel);

	}
}
