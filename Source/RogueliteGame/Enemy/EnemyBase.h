#pragma once

#include "CoreMinimal.h"
#include "AI/EnemyAIInterface.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyBase : public ACharacter, public IEnemyAIInterface
{
	GENERATED_BODY()

public:
	AEnemyBase();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	APatrolRoute* PatrolRoute;
};