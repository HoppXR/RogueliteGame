#include "EnemyHitZoneBase.h"

AEnemyHitZoneBase::AEnemyHitZoneBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	HitZoneIndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AttackIndicatorMesh"));
	HitZoneIndicatorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyHitZoneBase::ApplyDamage()
{
	if (HitZoneCollision) return;
	
	// do player damage logic
}
