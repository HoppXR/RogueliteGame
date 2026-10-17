#include "EnemyMelee.h"

AEnemyMelee::AEnemyMelee()
{
	AttackRadius = 150.f;
	DefendRadius = 300.f;
	WalkingSpeed = 100.f;
	JoggingSpeed = 175.f;
	SprintingSpeed = 250.f;
}

void AEnemyMelee::DefaultAttack_Implementation()
{
	UWorld* World = GetWorld();
	if (World && AttackHitZone)
	{
		FVector ForwardVector = GetActorForwardVector();
		
		FVector SpawnLocation = GetActorLocation() + (ForwardVector * 100);
		FRotator SpawnRotation = GetActorRotation();
		FActorSpawnParameters SpawnParams;
	
		AEnemyHitZoneBase* SpawnedHitZone = World->SpawnActor<AEnemyHitZoneBase>(
			AttackHitZone,
			SpawnLocation,
			SpawnRotation,
			SpawnParams
		);
		
		SpawnedHitZone->OnDestroyed.AddDynamic(this, &AEnemyMelee::OnAttackCompleted);
	}
}

void AEnemyMelee::OnAttackCompleted(AActor* DestroyedActor)
{
	OnAttackEnd.Broadcast();
}
