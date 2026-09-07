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
	
	if (MoveResult.Code == EPathFollowingRequestResult::AlreadyAtGoal) return EBTNodeResult::Succeeded;
	
	UPathFollowingComponent* PathComponent = AIController->GetPathFollowingComponent();
	if (!PathComponent) return EBTNodeResult::Failed;
	
	PathComponent->OnRequestFinished.RemoveAll(this);
	PathComponent->OnRequestFinished.AddUObject(
		this,
		&UBTT_MoveToIdealRange::OnMoveCompleted,
		&OwnerComp
	);
	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTT_MoveToIdealRange::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		AIController->StopMovement();
		
		if (UPathFollowingComponent* PathComponent = AIController->GetPathFollowingComponent())
		{
			PathComponent->OnRequestFinished.RemoveAll(this);
		}
	}
	FinishLatentAbort(OwnerComp);
	return EBTNodeResult::Aborted;
}


void UBTT_MoveToIdealRange::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result, UBehaviorTreeComponent* OwnerComp)
{
	if (!OwnerComp) return;
	
	AAIController* AIController = OwnerComp->GetAIOwner();
	if (AIController && AIController->GetPathFollowingComponent())
	{
		AIController->GetPathFollowingComponent()->OnRequestFinished.RemoveAll(this);
	}
	
	bool bSuccess = Result.IsSuccess();
	if (bSuccess)
	{
		FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	}
	else
	{
		FinishLatentTask(*OwnerComp, EBTNodeResult::Failed);
	} 
}
