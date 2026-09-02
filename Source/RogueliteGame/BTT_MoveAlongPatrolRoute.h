#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "Enemy/AI/PatrolRoute.h"
#include "Navigation/PathFollowingComponent.h"
#include "BTT_MoveAlongPatrolRoute.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_MoveAlongPatrolRoute : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
	UBTT_MoveAlongPatrolRoute();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
private:
	void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result, UBehaviorTreeComponent* OwnerComp, APatrolRoute* PatrolRoute);
};
