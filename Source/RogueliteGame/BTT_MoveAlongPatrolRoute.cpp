#include "BTT_MoveAlongPatrolRoute.h"
#include "AIController.h"
#include "Enemy/AI/EnemyAIInterface.h"

UBTT_MoveAlongPatrolRoute::UBTT_MoveAlongPatrolRoute()
{
	NodeName = "Move Along Patrol Route";
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTT_MoveAlongPatrolRoute::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	APawn* PawnController = AIController->GetPawn();
	
	if (!AIController || !PawnController) return EBTNodeResult::Failed;
	
	if (PawnController->GetClass()->ImplementsInterface(UEnemyAIInterface::StaticClass()))
	{
		APatrolRoute* PatrolRoute = IEnemyAIInterface::Execute_GetPatrolRoute(PawnController);
		
		if (!PatrolRoute) return EBTNodeResult::Failed;
		
		FVector TargetLocation = PatrolRoute->GetSplinePointAsWorldPosition();
		
		FAIMoveRequest MoveRequest;
		MoveRequest.SetGoalLocation(TargetLocation);
		MoveRequest.SetAcceptanceRadius(10.f);
		MoveRequest.SetUsePathfinding(true);
		
		
		FPathFollowingRequestResult MoveResult = AIController->MoveTo(MoveRequest);
		
		if (MoveResult.Code == EPathFollowingRequestResult::AlreadyAtGoal)
		{
			PatrolRoute->IncrementPatrolRoute();
			return EBTNodeResult::Succeeded;
		}
		
		if (MoveResult.Code != EPathFollowingRequestResult::RequestSuccessful) return EBTNodeResult::Failed;
			
		UPathFollowingComponent* PathComponent = AIController->GetPathFollowingComponent();
		if (!PathComponent) return EBTNodeResult::InProgress;
		
		PathComponent->OnRequestFinished.RemoveAll(this);
		PathComponent->OnRequestFinished.AddUObject(
			this,
			&UBTT_MoveAlongPatrolRoute::OnMoveCompleted,
			&OwnerComp,
			PatrolRoute
		);
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Failed;
}

EBTNodeResult::Type UBTT_MoveAlongPatrolRoute::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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

void UBTT_MoveAlongPatrolRoute::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result, UBehaviorTreeComponent* OwnerComp, APatrolRoute* PatrolRoute)
{
	if (!OwnerComp) return;
	
	AAIController* AIController = OwnerComp->GetAIOwner();
	if (AIController && AIController->GetPathFollowingComponent())
	{
		AIController->GetPathFollowingComponent()->OnRequestFinished.RemoveAll(this);
	}
	
	if (PatrolRoute)
	{
		PatrolRoute->IncrementPatrolRoute();
	}
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
}
