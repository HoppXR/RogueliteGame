// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectPool.h"

#include "PooledActor.h"


// Sets default values for this component's properties
UObjectPool::UObjectPool()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}


// Called when the game starts
void UObjectPool::BeginPlay()
{
	Super::BeginPlay();

	InitPool();
	
}


// Called every frame
void UObjectPool::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UObjectPool::InitPool()
{
	for (auto i = 0; i < PoolSize - 1; i++)
	{
		FActorSpawnParameters SpawnParams;
		auto Object = Cast<APooledActor>(GetWorld() ->SpawnActor<APooledActor>(PooledActor, SpawnParams));
		Object -> LifeSpan = TimeToLive ;
		ObjectPool.AddUnique(Object);
		Object ->SetInUse(false);
	}
}

APooledActor* UObjectPool::FindFirstAvailableActor()
{
	for (auto Element : ObjectPool)
	{
		if (!Element->InUse) return Element;
	}
	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Failed to find any Actors");
	return nullptr;
}

APooledActor* UObjectPool::SpawnFromPool(FTransform SpawnTransform)
{
	auto found = FindFirstAvailableActor();
	
	if (found)
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Spawned Actor");
		found -> SetActorTransform(SpawnTransform);
		found -> SetInUse(true);
		return found;
	}
	else
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"FailedToSpawn");
		return nullptr;
	}
}

