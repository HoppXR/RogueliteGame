#pragma once

#include "CoreMinimal.h"
#include "BTT_BaseTask.h"
#include "BTT_DefaultAttack.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_DefaultAttack : public UBTT_BaseTask
{
	GENERATED_BODY()
	
public:
	UBTT_DefaultAttack();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
private:
	UFUNCTION()
	void FinishedAttacking();
	
	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
};
