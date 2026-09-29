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
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(PawnController);
	
	if (!Enemy) return EBTNodeResult::Failed;
	
	Enemy->OnAttackEnd.AddDynamic(this, &UBTT_DefaultAttack::FinishedAttacking);
	IEnemyAIInterface::Execute_DefaultAttack(Enemy);
	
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
