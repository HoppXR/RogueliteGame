#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_BaseTask.generated.h"

/** Forward declaration instead of header (faster since it can only be used as pointer or reference) */
class AAIController;
class APawn;

/** Custom BTTaskNode with helper functions */
UCLASS(Abstract)
class ROGUELITEGAME_API UBTT_BaseTask : public UBTTaskNode
{
	GENERATED_BODY()
	
protected:
	/** Helper function to get rid of boilerplate code for checking if owners are valid */
	bool SanityCheck(UBehaviorTreeComponent& OwnerComp, AAIController*& OutController, APawn*& OutPawn) const;
};
