#include "BTT_MoveToIdealRange.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Navigation/PathFollowingComponent.h"

UBTT_MoveToIdealRange::UBTT_MoveToIdealRange()
{
	NodeName = "Move To Ideal Range";
}

EBTNodeResult::Type UBTT_MoveToIdealRange::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	AAIController* AIController = nullptr;
	APawn* PawnController = nullptr;
	
	if (!BlackboardComp || !SanityCheck(OwnerComp, AIController, PawnController)) return EBTNodeResult::Failed;

	UObject* AttackTargetKeyValue = BlackboardComp->GetValueAsObject(AttackTarget.SelectedKeyName);
	AActor* Target = Cast<AActor>(AttackTargetKeyValue);
	
	float Range = BlackboardComp->GetValueAsFloat(IdealRange.SelectedKeyName);
	
	if (!Target) return EBTNodeResult::Failed;
	
	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(Range);
	MoveRequest.SetUsePathfinding(true);
	
	FPathFollowingRequestResult MoveResult = AIController->MoveTo(MoveRequest);
	
	if (MoveResult.Code == EPathFollowingRequestResult::Failed) return EBTNodeResult::Failed;
	
	if (MoveResult.Code == EPathFollowingRequestResult::RequestSuccessful) return EBTNodeResult::Succeeded;
	
	return EBTNodeResult::Failed;
}
