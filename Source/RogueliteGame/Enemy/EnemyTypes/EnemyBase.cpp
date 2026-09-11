#include "EnemyBase.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
}

void AEnemyBase::DefaultAttack()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Attack"));
	
	OnAttackEnd.Broadcast();
}

APatrolRoute* AEnemyBase::GetPatrolRoute_Implementation()
{
	return PatrolRoute;
}

float AEnemyBase::SetMovementSpeed_Implementation(EMovementSpeed SpeedValue)
{
	switch (SpeedValue)
	{
		case EMovementSpeed::Idle:
			return 0;
		
		case EMovementSpeed::Walking:
			return WalkingSpeed;
		
		case EMovementSpeed::Jogging:
			return JoggingSpeed;
		
		case EMovementSpeed::Sprinting:
			return SprintingSpeed;
		
		default:
			return 0;
	}
}

void AEnemyBase::GetIdealRange_Implementation(float& OutAttackRadius, float& OutDefendRadius) const
{
	OutAttackRadius = AttackRadius;
	OutDefendRadius = DefendRadius;
}
