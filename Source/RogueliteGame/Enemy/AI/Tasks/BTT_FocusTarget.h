#pragma once

#include "CoreMinimal.h"
#include "BTT_BaseTask.h"
#include "BTT_FocusTarget.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_FocusTarget : public UBTT_BaseTask
{
	GENERATED_BODY()
	
public:
	UBTT_FocusTarget();
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FBlackboardKeySelector AttackTarget;
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
