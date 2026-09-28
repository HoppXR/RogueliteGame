#include "BTT_DefaultAttack.h"
#include "AIController.h"
#include "RogueliteGame/Enemy/EnemyTypes/EnemyBase.h"

UBTT_DefaultAttack::UBTT_DefaultAttack()
{
	NodeName = "Default Attack";
}

EBTNodeResult::Type UBTT_DefaultAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = nullptr;
	APawn* PawnController = nullptr;
	
	if (!SanityCheck(OwnerComp, AIController, PawnController)) return EBTNodeResult::Failed;
	
	CachedOwnerComp = &OwnerComp;
	
	if (!PawnController->Implements<UEnemyAIInterface>()) return EBTNodeResult::Failed;
	
	IEnemyAIInterface::Execute_DefaultAttack(PawnController);
	
	return EBTNodeResult::InProgress;
}

void UBTT_DefaultAttack::FinishedAttacking()
{
	if (!CachedOwnerComp) return;
	
	AAIController* AIController = CachedOwnerComp->GetAIOwner();
	if (!AIController) return;
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(AIController->GetPawn());
	if (!Enemy) return;
		
	Enemy->OnAttackEnd.RemoveAll(this);
	FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
}
