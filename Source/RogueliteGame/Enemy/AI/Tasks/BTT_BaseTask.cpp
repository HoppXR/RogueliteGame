#include "BTT_BaseTask.h"
#include "AIController.h"

bool UBTT_BaseTask::SanityCheck(UBehaviorTreeComponent& OwnerComp, AAIController*& OutController, APawn*& OutPawn) const
{
	OutController = OwnerComp.GetAIOwner();
	if (!OutController) return false;
	
	OutPawn = OutController->GetPawn();
	return OutPawn != nullptr;
}
