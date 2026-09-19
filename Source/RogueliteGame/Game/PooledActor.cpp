
#include "PooledActor.h"

APooledActor::APooledActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APooledActor::BeginPlay()
{
	Super::BeginPlay();
	SetInUse(false);
}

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

