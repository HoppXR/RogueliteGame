#include "BTD_CanSeeTarget.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTD_CanSeeTarget::UBTD_CanSeeTarget()
{
	NodeName = "Can See Target";
	bNotifyTick = true;
}

bool UBTD_CanSeeTarget::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
	/** Boiler plate code make base class with function later */
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return false;
	
	APawn* PawnController = AIController->GetPawn();
	if (!PawnController) return false;
	
	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp) return false;
		
	UObject* KeyValue = BlackboardComp->GetValueAsObject(AttackTarget.SelectedKeyName);
	AActor* TargetActor = Cast<AActor>(KeyValue);
	
	/** Boiler plate code end */
	
	if (!TargetActor) return false;
		
	FHitResult HitResult;
	
	FVector TargetActorLocation = TargetActor->GetActorLocation();
	FVector ActorLocation = PawnController->GetActorLocation();
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(PawnController);
	
	ECollisionChannel TraceChannel = ECC_Visibility;
	
	bool bHitData = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		ActorLocation,
		TargetActorLocation,
		TraceChannel,
		QueryParams
	);
	
	return !bHitData;
}

void UBTD_CanSeeTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	ConditionalFlowAbort(OwnerComp, EBTDecoratorAbortRequest::ConditionResultChanged);
}
