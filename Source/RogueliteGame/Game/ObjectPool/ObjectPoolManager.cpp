#include "ObjectPoolManager.h"
#include "ObjectPool.h"
#include "PooledActor.h"


AObjectPoolManager::AObjectPoolManager()
{
	PrimaryActorTick.bCanEverTick = true;
	BulletPool = CreateDefaultSubobject<UObjectPool>(TEXT("BulletPool"));
}

void AObjectPoolManager::BeginPlay()
{
	Super::BeginPlay();
    GetComponents<UObjectPool>(CachedPools);

	
}

void AObjectPoolManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

UObjectPool* AObjectPoolManager::FindObjectPool(TSubclassOf<APooledActor> TargetClass)
{
	for (UObjectPool* Pool : CachedPools)
	{
		if (Pool && Pool->PooledActor == TargetClass)
		{
			return Pool;
		}
	}
	UE_LOG(LogTemp, Error, TEXT("Actor not Found"));
	return nullptr;
}

