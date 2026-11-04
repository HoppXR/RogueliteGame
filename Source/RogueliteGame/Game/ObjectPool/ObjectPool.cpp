

#include "ObjectPool.h"

#include "PooledActor.h"


UObjectPool::UObjectPool()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UObjectPool::BeginPlay()
{
	Super::BeginPlay();
	InitPool();
}

void UObjectPool::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

APooledActor* UObjectPool::SpawnPoolObject()
{
	FActorSpawnParameters SpawnParams;
	APooledActor* Object = Cast<APooledActor>(GetWorld()->SpawnActor<APooledActor>(PooledActor, SpawnParams));
	Object->LifeSpan = TimeToLive;
	ObjectPool.AddUnique(Object);
	return Object;
}

void UObjectPool::InitPool()
{
	for (int i = 0; i < PoolSize - 1; i++)
	{
		APooledActor* Object = SpawnPoolObject();
		Object->SetInUse(false);
	}
}

APooledActor* UObjectPool::FindFirstAvailableActor()
{
	for (APooledActor* Element : ObjectPool)
	{
		if (!Element->InUse) return Element;
	}
	auto PoolActor = SpawnPoolObject(); 
	PoolActor->SetInUse(true);
	return PoolActor;
}

APooledActor* UObjectPool::SpawnFromPool(FTransform SpawnTransform)
{
	APooledActor* FoundPooledActor = FindFirstAvailableActor();

	if (!FoundPooledActor) return nullptr;

	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "Spawned Actor");
	FoundPooledActor->SetActorTransform(SpawnTransform);
	FoundPooledActor->SetInUse(true);
	return FoundPooledActor;
	
}

