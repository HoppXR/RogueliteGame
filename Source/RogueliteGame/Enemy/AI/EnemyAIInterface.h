#pragma once

#include "CoreMinimal.h"
#include "EnemyEnums.h"
#include "PatrolRoute.h"
#include "UObject/Interface.h"
#include "EnemyAIInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UEnemyAIInterface : public UInterface
{
	GENERATED_BODY()
};

class ROGUELITEGAME_API IEnemyAIInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	APatrolRoute* GetPatrolRoute();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	float SetMovementSpeed(EMovementSpeed SpeedValue);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void GetIdealRange(float& OutAttackRadius, float& OutDefendRadius) const;
};
