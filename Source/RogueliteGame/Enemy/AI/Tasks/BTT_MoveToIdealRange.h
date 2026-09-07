#pragma once

#include "CoreMinimal.h"
#include "BTT_BaseTask.h"
#include "Navigation/PathFollowingComponent.h"
#include "BTT_MoveToIdealRange.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_MoveToIdealRange : public UBTT_BaseTask
{
	GENERATED_BODY()
	
public:
	UBTT_MoveToIdealRange();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector AttackTarget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector IdealRange;
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
private:
	void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result, UBehaviorTreeComponent* OwnerComp);
};
