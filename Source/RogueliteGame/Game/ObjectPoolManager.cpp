// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectPoolManager.h"


// Sets default values
AObjectPoolManager::AObjectPoolManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AObjectPoolManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AObjectPoolManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UObjectPool* AObjectPoolManager::FindObjectPool(TSubclassOf<APooledActor> TargetClass)
{
	TArray<UObjectPool*> Pools;
	this -> GetComponents<UObjectPool>(Pools);
	for (UObjectPool* Pool : Pools)
	{
		if (Pool && Pool -> PooledActor == TargetClass)
		{
			return Pool;
		}	
	}
	UE_LOG(LogTemp,Error, TEXT("Actor not Found"));
	return nullptr;

}

