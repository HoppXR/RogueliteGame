#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RogueliteGame/Enemy/AI/EnemyAIInterface.h"
#include "EnemyBase.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnAttackEnd);
class UBehaviorTree;

UCLASS(Abstract)
class ROGUELITEGAME_API AEnemyBase : public ACharacter, public IEnemyAIInterface
{
	GENERATED_BODY()

public:
	AEnemyBase();

	FOnAttackEnd OnAttackEnd;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* BTAsset;
	
	virtual void DefaultAttack();
	
	virtual APatrolRoute* GetPatrolRoute_Implementation() override;
	virtual float SetMovementSpeed_Implementation(EMovementSpeed SpeedValue) override;
	virtual void GetIdealRange_Implementation(float& OutAttackRadius, float& OutDefendRadius) const override;
	
protected:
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