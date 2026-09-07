#include "BTD_IsWithinIdealRange.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTD_IsWithinIdealRange::UBTD_IsWithinIdealRange()
{
	NodeName = "Is Within Ideal Range";
	bNotifyTick = true;
}

bool UBTD_IsWithinIdealRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return false;
	
	APawn* PawnController = AIController->GetPawn();
	if (!PawnController) return false;
	
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp) return false;
		
	UObject* KeyValue = BlackboardComp->GetValueAsObject(AttackTarget.SelectedKeyName);
	AActor* TargetActor = Cast<AActor>(KeyValue);
		
	if (TargetActor)
	{
		float Distance = TargetActor->GetDistanceTo(PawnController);
		float Range = BlackboardComp->GetValueAsFloat(IdealRange.SelectedKeyName);
			
		return Distance - ErrorMargin <= Range;
	}
	return false;
}

void UBTD_IsWithinIdealRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	ConditionalFlowAbort(OwnerComp, EBTDecoratorAbortRequest::ConditionResultChanged);
}