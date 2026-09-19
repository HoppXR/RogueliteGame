#include "EnemyRanged.h"

AEnemyRanged::AEnemyRanged()
{
	AttackRadius = 600.f;
	DefendRadius = 600.f;
	WalkingSpeed = 150.f;
	JoggingSpeed = 250.f;
	SprintingSpeed = 400.f;
}

void AEnemyRanged::DefaultAttack()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Ranged Enemy Attack"));
	OnAttackEnd.Broadcast();
}
