#pragma once

#include "CoreMinimal.h"
#include "AI/EnemyAIInterface.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnAttackEnd);

UCLASS()
class ROGUELITEGAME_API AEnemyBase : public ACharacter, public IEnemyAIInterface
{
	GENERATED_BODY()

public:
	AEnemyBase();

	FOnAttackEnd OnAttackEnd;
	
	virtual void DefaultAttack();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APatrolRoute* PatrolRoute;
};