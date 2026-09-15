#include "EnemyBase.h"

#include "GameFramework/CharacterMovementComponent.h"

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
	float TargetSpeed = 0.f;
	
	switch (SpeedValue)
	{
		case EMovementSpeed::Idle:
			TargetSpeed = 0;
			break;
		case EMovementSpeed::Walking:
			TargetSpeed = WalkingSpeed;
			break;
		case EMovementSpeed::Jogging:
			TargetSpeed = JoggingSpeed;
			break;
		case EMovementSpeed::Sprinting:
			TargetSpeed = SprintingSpeed;
			break;
		default:
			TargetSpeed = 0.f;
			break;
	}
	
	if (UCharacterMovementComponent* MoveComponent = GetCharacterMovement())
	{
		MoveComponent->MaxWalkSpeed = TargetSpeed;
	}
	
	return TargetSpeed;
}

void AEnemyBase::GetIdealRange_Implementation(float& OutAttackRadius, float& OutDefendRadius) const
{
	OutAttackRadius = AttackRadius;
	OutDefendRadius = DefendRadius;
}
