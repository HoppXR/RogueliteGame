#include "ObjectPoolManager.h"


AObjectPoolManager::AObjectPoolManager()
{
	PrimaryActorTick.bCanEverTick = true;
	BulletPool = CreateDefaultSubobject<UObjectPool>(TEXT("BulletPool"));
}

void AObjectPoolManager::BeginPlay()
{
	Super::BeginPlay();
}

void AObjectPoolManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UObjectPool* AObjectPoolManager::FindObjectPool(TSubclassOf<APooledActor> TargetClass)
{
	TArray<UObjectPool*> Pools;
	GetComponents<UObjectPool>(Pools);
	for (UObjectPool* Pool : Pools)
	{
		if (Pool && Pool->PooledActor == TargetClass)
		{
			return Pool;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("Actor not Found"));
	return nullptr;
}

