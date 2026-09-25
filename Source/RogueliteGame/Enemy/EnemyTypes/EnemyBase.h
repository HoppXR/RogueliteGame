#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/Character.h"
#include "RogueliteGame/Enemy/AI/EnemyAIInterface.h"
#include "RogueliteGame/HealthSystem/DamageableInterface.h"
#include "RogueliteGame/HealthSystem/HealthBarWidget.h"
#include "RogueliteGame/HealthSystem/HealthSystemComponent.h"
#include "EnemyBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttackEnd);
class UBehaviorTree;

UCLASS(Abstract)
class ROGUELITEGAME_API AEnemyBase : public ACharacter, public IEnemyAIInterface, public IDamageableInterface
{
	GENERATED_BODY()

public:
	AEnemyBase();
	
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHealthSystemComponent* HealthSystemComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetComponent* HealthBarWidgetComponent;
	
	/** make sure to set the widget class in blueprint editor */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UHealthBarWidget> HealthBarWidgetClass;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttackEnd OnAttackEnd;
	
	/** dont forget to set in blueprint editor */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* BTAsset;
	
	UFUNCTION(Blueprintable)
	virtual void DefaultAttack();
	
	// AI interface function implementations
	virtual APatrolRoute* GetPatrolRoute_Implementation() override;
	virtual float SetMovementSpeed_Implementation(EMovementSpeed SpeedValue) override;
	virtual void GetIdealRange_Implementation(float& OutAttackRadius, float& OutDefendRadius) const override;
	
	// Damageable interface function implementations
	virtual float GetCurrentHealth_Implementation() override;
	virtual float GetMaxHealth_Implementation() override;
	virtual bool GetIsDead_Implementation() override;
	virtual void Heal_Implementation(float HealAmount, AActor* Healer) override;
	virtual bool TakeDamage_Implementation(FDamageInfo DamageInfo) override;
	
protected:
	UFUNCTION(Blueprintable)
	virtual void HandleDeath();
	
	UFUNCTION(Blueprintable)
	virtual void HandleDamageTaken(FDamageInfo DamageInfo);
	
	UFUNCTION(Blueprintable)
	virtual void HandleDamageAvoided(FDamageInfo DamageInfo);
	
	UFUNCTION(Blueprintable)
	virtual void HandleHealReceived(float HealAmount, AActor* Healer);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UHealthBarWidget* HealthBarWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APatrolRoute* PatrolRoute;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DefendRadius;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float WalkingSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float JoggingSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SprintingSpeed;
};