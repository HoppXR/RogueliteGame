#include "EnemyBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/HealthSystem/HealthBarWidget.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	HealthSystemComponent = CreateDefaultSubobject<UHealthSystemComponent>(TEXT("HealthSystemComponent"));
	
	HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidgetComponent"));
	HealthBarWidgetComponent->SetupAttachment(GetMesh());
	HealthBarWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	
	HealthSystemComponent->OnDeath.AddDynamic(this, &AEnemyBase::HandleDeath);
	HealthSystemComponent->OnDamageTaken.AddDynamic(this, &AEnemyBase::HandleDamageTaken);
	HealthSystemComponent->OnDamageAvoided.AddDynamic(this, &AEnemyBase::HandleDamageAvoided);
	HealthSystemComponent->OnHealReceived.AddDynamic(this, &AEnemyBase::HandleHealReceived);
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
	HealthBarWidgetComponent->SetWidgetClass(HealthBarWidgetClass);
	HealthBarWidget = Cast<UHealthBarWidget>(HealthBarWidgetComponent->GetUserWidgetObject());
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

float AEnemyBase::GetCurrentHealth_Implementation()
{
	return HealthSystemComponent->GetCurrentHealth();
}

float AEnemyBase::GetMaxHealth_Implementation()
{
	return HealthSystemComponent->GetMaxHealth();
}

bool AEnemyBase::GetIsDead_Implementation()
{
	return HealthSystemComponent->GetIsDead();
}

void AEnemyBase::Heal_Implementation(float HealAmount, AActor* Healer)
{
	HealthSystemComponent->Heal(HealAmount, Healer);
}

bool AEnemyBase::TakeDamage_Implementation(FDamageInfo DamageInfo)
{
	return HealthSystemComponent->TakeDamage(DamageInfo);
}

void AEnemyBase::HandleDeath()
{
	
}

void AEnemyBase::HandleDamageTaken(FDamageInfo DamageInfo)
{
	
}

void AEnemyBase::HandleDamageAvoided(FDamageInfo DamageInfo)
{
	
}

void AEnemyBase::HandleHealReceived(float HealAmount, AActor* Healer)
{
	
}
