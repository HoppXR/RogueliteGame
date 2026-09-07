// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeaponComp.h"

#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Controller/WeaponController.h"


// Sets default values
ABaseWeaponComp::ABaseWeaponComp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	WeaponTempMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TempWeaponMesh"));
	WeaponMesh =  CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	

}
// Called when the game starts or when spawned
void ABaseWeaponComp::BeginPlay()
{
	Super::BeginPlay();
	FOnExpGained.AddUniqueDynamic(this, &ABaseWeaponComp::OnExpGained);
	
	SetExpForCurrentLevel();	
	
	if (const auto MainPlayer = UCustomGameInstance::GetMainPlayer())
	{
		WeaponOwner = MainPlayer;
	}
	if (WeaponOwner)
	{
		TArray<UWeaponController*> Controllers;
		GetComponents(Controllers);
		for (auto PlayerBase =  Cast<APlayerCharacterBase>(WeaponOwner); auto Controller : Controllers)
		{
			Controller -> SetUpController(PlayerBase,WeaponMesh);
		}
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1,1.0f,FColor::Blue, "Weapon owner inval");
	}
	
}

// Called every frame
void ABaseWeaponComp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	
	
}
bool ABaseWeaponComp::HasLeveled()
{
	const auto GainedLevel = CurWeaponExp >= ExpForNextLevel;
	if (GainedLevel)
	{
		WeaponLevel++;
	}
	return GainedLevel;
}

void ABaseWeaponComp::SetExpForCurrentLevel()
{
	ExpForNextLevel = LevelUpCurve.Eval(WeaponLevel,"");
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






