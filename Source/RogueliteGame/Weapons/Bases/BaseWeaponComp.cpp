// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeaponComp.h"

#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Controller/WeaponController.h"


ABaseWeaponComp::ABaseWeaponComp()
{
	PrimaryActorTick.bCanEverTick = false;
	WeaponTempMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TempWeaponMesh"));
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
}

void ABaseWeaponComp::BeginPlay()
{
	Super::BeginPlay();

	FOnExpGained.AddUniqueDynamic(this, &ABaseWeaponComp::OnExpGained);
	SetExpForCurrentLevel();

	if (APlayerCharacterBase* MainPlayer = UCustomGameInstance::GetMainPlayer())
	{
		WeaponOwner = MainPlayer;
	}

	if (WeaponOwner)
	{
		TArray<UWeaponController*> Controllers;
		GetComponents(Controllers);
		for (APlayerCharacterBase* PlayerBase = Cast<APlayerCharacterBase>(WeaponOwner); UWeaponController* Controller :
		     Controllers)
		{
			Controller->SetUpController(PlayerBase, WeaponMesh);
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
	ExpForNextLevel = LevelUpCurve.Eval(WeaponLevel, "");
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
