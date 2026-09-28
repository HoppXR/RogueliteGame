#include "EnemyRanged.h"

AEnemyRanged::AEnemyRanged()
{
	AttackRadius = 600.f;
	DefendRadius = 600.f;
	WalkingSpeed = 150.f;
	JoggingSpeed = 250.f;
	SprintingSpeed = 400.f;
}

void AEnemyRanged::DefaultAttack_Implementation()
{
	UWorld* World = GetWorld();
	if (World && ProjectileClass)
	{
		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = GetActorRotation();
		FActorSpawnParameters SpawnParams;
		
		ATempEnemyProjectileBase* SpawnedProjectile = World->SpawnActor<ATempEnemyProjectileBase>(
			ProjectileClass,
			SpawnLocation, 
			SpawnRotation, 
			SpawnParams
		);
		
		if (SpawnedProjectile)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Ranged Enemy Attack"));
			OnAttackEnd.Broadcast();
		}
	}
}
