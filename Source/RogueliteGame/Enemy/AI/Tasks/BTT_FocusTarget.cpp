#include "BTT_FocusTarget.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTT_FocusTarget::UBTT_FocusTarget()
{
	NodeName = "Focus Target";
}

EBTNodeResult::Type UBTT_FocusTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	
	if (!AIController || !BlackboardComp) return EBTNodeResult::Failed;
	
	UObject* KeyValue = BlackboardComp->GetValueAsObject(AttackTarget.SelectedKeyName);
	AActor* TargetActor = Cast<AActor>(KeyValue);
	AIController->SetFocus(TargetActor);
	
	return EBTNodeResult::Succeeded;
}
