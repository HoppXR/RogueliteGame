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
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(PawnController);
	if (!Enemy) return EBTNodeResult::Failed;
	
	Enemy->OnAttackEnd.AddUObject(this, &UBTT_DefaultAttack::FinishedAttacking, &OwnerComp);
	Enemy->DefaultAttack();
	
	return EBTNodeResult::InProgress;
}

void UBTT_DefaultAttack::FinishedAttacking(UBehaviorTreeComponent* OwnerComp)
{
	if (!OwnerComp) return;
	
	AAIController* AIController = OwnerComp->GetAIOwner();
	if (!AIController) return;
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(AIController->GetPawn());
	if (!Enemy) return;
		
	Enemy->OnAttackEnd.RemoveAll(this);
	FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
}
