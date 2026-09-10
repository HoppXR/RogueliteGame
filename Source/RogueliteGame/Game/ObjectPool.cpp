

#include "ObjectPool.h"

#include "PooledActor.h"


UObjectPool::UObjectPool()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UObjectPool::BeginPlay()
{
	Super::BeginPlay();
	InitPool();
}


void UObjectPool::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UObjectPool::InitPool()
{
	for (int i = 0; i < PoolSize - 1; i++)
	{
		FActorSpawnParameters SpawnParams;
		APooledActor* Object = Cast<APooledActor>(GetWorld()->SpawnActor<APooledActor>(PooledActor, SpawnParams));
		Object->LifeSpan = TimeToLive;
		ObjectPool.AddUnique(Object);
		Object->SetInUse(false);
	}
}

APooledActor* UObjectPool::FindFirstAvailableActor()
{
	for (APooledActor* Element : ObjectPool)
	{
		if (!Element->InUse) return Element;
	}
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "Failed to find any Actors");
	return nullptr;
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

