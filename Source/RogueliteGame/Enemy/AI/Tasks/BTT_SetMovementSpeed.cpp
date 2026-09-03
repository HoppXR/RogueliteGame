#include "BTT_SetMovementSpeed.h"
#include "AIController.h"
#include "RogueliteGame/Enemy/AI/EnemyAIInterface.h"

UBTT_SetMovementSpeed::UBTT_SetMovementSpeed()
{
	NodeName = "Set Movement Speed";
}

EBTNodeResult::Type UBTT_SetMovementSpeed::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = nullptr;
	APawn* PawnController = nullptr;
	
	if (!SanityCheck(OwnerComp, AIController, PawnController)) return EBTNodeResult::Failed;
	
	if (!PawnController->GetClass()->ImplementsInterface(UEnemyAIInterface::StaticClass())) return EBTNodeResult::Failed;
		
	IEnemyAIInterface::Execute_SetMovementSpeed(PawnController, MovementSpeed);
	return EBTNodeResult::Succeeded;
}
