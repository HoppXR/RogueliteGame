#include "EnemyBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/HealthSystem/HealthBarWidget.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = false;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	
	HealthSystemComponent = CreateDefaultSubobject<UHealthSystemComponent>(TEXT("HealthSystemComponent"));
	
	HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidgetComponent"));
	HealthBarWidgetComponent->SetupAttachment(GetMesh());
	HealthBarWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (HealthSystemComponent)
	{
//		HealthSystemComponent->OnDeath.AddDynamic(this, &AEnemyBase::HandleDeath);
//		HealthSystemComponent->OnDamageTaken.AddDynamic(this, &AEnemyBase::HandleDamageTaken);
//		HealthSystemComponent->OnDamageAvoided.AddDynamic(this, &AEnemyBase::HandleDamageAvoided);
//		HealthSystemComponent->OnHealReceived.AddDynamic(this, &AEnemyBase::HandleHealReceived);
	}
	
	HealthBarWidgetComponent->SetWidgetClass(HealthBarWidgetClass);
	HealthBarWidget = Cast<UHealthBarWidget>(HealthBarWidgetComponent->GetUserWidgetObject());
	HealthBarWidget->InitHealthPercent(Execute_GetHealthPercentage(this));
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

void AEnemyBase::DefaultAttack_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Attack"));
	
	OnAttackEnd.Broadcast();
}

float AEnemyBase::GetCurrentHealth_Implementation()
{
	return HealthSystemComponent->GetCurrentHealth();
}

float AEnemyBase::GetMaxHealth_Implementation()
{
	return HealthSystemComponent->GetMaxHealth();
}

float AEnemyBase::GetHealthPercentage_Implementation()
{
	return HealthSystemComponent->GetHealthPercentage();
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

void AEnemyBase::HandleDeath_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Death"));
	
	UCustomGameInstance::GetMainPlayer()->WeaponsManager->CurWeapon->FOnExpGained.Broadcast(100);
	// temp death logic
	Destroy();
}

void AEnemyBase::HandleDamageTaken_Implementation(FDamageInfo DamageInfo)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Damage Taken"));
	HealthBarWidget->UpdateHealthBar(this);
}

void AEnemyBase::HandleDamageAvoided_Implementation(FDamageInfo DamageInfo)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Damage Avoided"));
}

void AEnemyBase::HandleHealReceived_Implementation(float HealAmount, AActor* Healer)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Default Enemy Heal Received"));
	HealthBarWidget->UpdateHealthBar(this);
}
