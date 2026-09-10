
#include "PooledActor.h"

APooledActor::APooledActor()
{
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

