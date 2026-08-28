// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeaponComp.h"


// Sets default values
ABaseWeaponComp::ABaseWeaponComp()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	WeaponTempMesh = CreateDefaultSubobject<UStaticMesh>("TempWeaponMesh");
}

// Called when the game starts or when spawned
void ABaseWeaponComp::BeginPlay()
{
	Super::BeginPlay();
	
	
}

// Called every frame
void ABaseWeaponComp::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseWeaponComp::HasLevel(bool GainedLevel)
{
	
}
