#pragma once

#include "CoreMinimal.h"
#include "EnemyEnums.h"
#include "PatrolRoute.h"
#include "UObject/Interface.h"
#include "EnemyAIInterface.generated.h"

UINTERFACE(MinimalAPI)
class UEnemyAIInterface : public UInterface
{
	GENERATED_BODY()
};

class ROGUELITEGAME_API IEnemyAIInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	APatrolRoute* GetPatrolRoute();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	float SetMovementSpeed(EMovementSpeed SpeedValue);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void GetIdealRange(float& OutAttackRadius, float& OutDefendRadius) const;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void DefaultAttack();
};
