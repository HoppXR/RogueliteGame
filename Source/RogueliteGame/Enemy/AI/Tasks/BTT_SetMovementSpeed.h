#pragma once

#include "CoreMinimal.h"
#include "BTT_BaseTask.h"
#include "RogueliteGame/Enemy/AI/EnemyEnums.h"
#include "BTT_SetMovementSpeed.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_SetMovementSpeed : public UBTT_BaseTask
{
	GENERATED_BODY()
	
public:
	UBTT_SetMovementSpeed();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EMovementSpeed MovementSpeed;
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
