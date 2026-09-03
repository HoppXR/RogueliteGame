#pragma once

#include "CoreMinimal.h"
#include "BTT_BaseTask.h"
#include "BTT_ClearFocus.generated.h"

UCLASS()
class ROGUELITEGAME_API UBTT_ClearFocus : public UBTT_BaseTask
{
	GENERATED_BODY()
	
public:
	UBTT_ClearFocus();
	
protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
