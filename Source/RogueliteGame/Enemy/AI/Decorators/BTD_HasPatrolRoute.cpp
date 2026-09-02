#include "BTD_HasPatrolRoute.h"
#include "AIController.h"
#include "RogueliteGame/Enemy/AI/EnemyAIInterface.h"

UBTD_HasPatrolRoute::UBTD_HasPatrolRoute()
{
	NodeName = "Has Patrol Route";
}

bool UBTD_HasPatrolRoute::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return false;
	
	APawn* PawnController = AIController->GetPawn();
	if (!PawnController) return false;
	
	if (PawnController->GetClass()->ImplementsInterface(UEnemyAIInterface::StaticClass()))
	{
		APatrolRoute* PatrolRoute = IEnemyAIInterface::Execute_GetPatrolRoute(PawnController);
		return IsValid(PatrolRoute);
	}
	return false;
}