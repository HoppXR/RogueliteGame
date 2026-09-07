// Fill out your copyright notice in the Description page of Project Settings.


#include "PooledActor.h"

#include "Kismet/KismetSystemLibrary.h"


// Sets default values
APooledActor::APooledActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void APooledActor::BeginPlay()
{
	Super::BeginPlay();
	SetInUse(false);
}

// Called every frame
void APooledActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APooledActor::SetInUse(bool bInUse)
{
	InUse = bInUse;
	SetActorEnableCollision(bInUse);
	SetActorHiddenInGame(!bInUse);
	SetActorTickEnabled(bInUse);
	GetWorldTimerManager().ClearTimer(LifeSpanTimer);
	
	if (bInUse)
	{
		GetWorldTimerManager().SetTimer(LifeSpanTimer, this , &APooledActor::ReturnToPool,LifeSpan);
	}
	
}

void APooledActor::ReturnToPool()
{
	SetInUse(false);
}

