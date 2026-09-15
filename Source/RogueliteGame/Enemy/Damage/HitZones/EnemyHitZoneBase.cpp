#include "EnemyHitZoneBase.h"

AEnemyHitZoneBase::AEnemyHitZoneBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	HitZoneIndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AttackIndicatorMesh"));
	HitZoneIndicatorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyHitZoneBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	GetWorld()->GetTimerManager().SetTimer(
		DamageTimerHandle,
		this,
		&AEnemyHitZoneBase::ApplyDamage,
		DamageDelayTime,
		false
	);
}

void AEnemyHitZoneBase::ApplyDamage()
{
	if (!HitZoneCollision) return;
	
	TArray<AActor*> OverlappingActors;
	HitZoneCollision->GetOverlappingActors(OverlappingActors);
	
	for (AActor* Actor : OverlappingActors)
	{
		// TODO: check if player was hit and do damage
	}
	
	/** Destroy self after damage logic */
	this->Destroy();
}
