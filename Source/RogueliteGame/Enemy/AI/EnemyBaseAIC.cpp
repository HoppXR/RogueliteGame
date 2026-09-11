#include "EnemyBaseAIC.h"

#include "EnemyAIInterface.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameFramework/Character.h"
#include "RogueliteGame/Enemy/EnemyTypes/EnemyBase.h"

AEnemyBaseAIC::AEnemyBaseAIC()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
}

void AEnemyBaseAIC::OnPossess(APawn* Enemy)
{
	Super::OnPossess(Enemy);

	if (AIPerception)
	{
		AIPerception->OnPerceptionUpdated.AddDynamic(this, &AEnemyBaseAIC::HandleOnPerceptionUpdated);
	}
	
	if (AEnemyBase* EnemyBase = Cast<AEnemyBase>(Enemy))
	{
		RunBehaviorTree(EnemyBase->BTAsset);
		SetStateAsPassive();
	}
	
	if (Enemy->Implements<UEnemyAIInterface>()) 
	{
		IEnemyAIInterface::Execute_GetIdealRange(Enemy, AttackRadius, DefendRadius);
	}
	
	if (Blackboard)
	{
		Blackboard->SetValueAsFloat(AttackRadiusKeyName, AttackRadius);
		Blackboard->SetValueAsFloat(DefendRadiusKeyName, DefendRadius);
	}
}

void AEnemyBaseAIC::HandleOnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
	for (AActor* Actor : UpdatedActors)
	{
		CanSenseActor(Actor, EAISense::Sight, bSensed);
		if (bSensed)
		{
			HandleSensed(Actor);
			bSensed = false;
		}
		
		CanSenseActor(Actor, EAISense::Damage, bSensed);
		if (bSensed)
		{
			HandleSensed(Actor);
			bSensed = false;
		}
	}
}

EAIState AEnemyBaseAIC::GetCurrentState()
{
	uint8 ByteStateValue = Blackboard->GetValueAsEnum(StateKeyName);
	return static_cast<EAIState>(ByteStateValue);
}

void AEnemyBaseAIC::SetStateAsPassive()
{
	Blackboard->SetValueAsEnum(StateKeyName, static_cast<uint8>(EAIState::Passive));
}

void AEnemyBaseAIC::SetStateAsAttacking(AActor* Actor)
{
	Blackboard->SetValueAsObject(AttackTargetKeyName, Actor);
	Blackboard->SetValueAsEnum(StateKeyName, static_cast<uint8>(EAIState::Attacking));
	AttackTarget = Actor;
}

void AEnemyBaseAIC::SetStateAsDead()
{
	Blackboard->SetValueAsEnum(StateKeyName, static_cast<uint8>(EAIState::Dead));
	
	// do death logic
}

void AEnemyBaseAIC::SetStateAsFrozen()
{
	Blackboard->SetValueAsEnum(StateKeyName, static_cast<uint8>(EAIState::Frozen));
	
	// do frozen logic
}

void AEnemyBaseAIC::CanSenseActor(AActor* Actor, EAISense Sense, bool& OutCanSense)
{
	FActorPerceptionBlueprintInfo Info;
	AIPerception->GetActorsPerception(Actor, Info);
	
	for (FAIStimulus Stimulus : Info.LastSensedStimuli)
	{
		TSubclassOf<UAISense> SenseClass = UAIPerceptionSystem::GetSenseClassForStimulus(GetWorld(), Stimulus);
		
		if (!SenseClass) return;
		
		switch (Sense)
		{
			case EAISense::Sight:
				OutCanSense = Stimulus.WasSuccessfullySensed();
				break;
			
			case EAISense::Damage:
				OutCanSense = Stimulus.WasSuccessfullySensed();
				break;
			
			default:
				OutCanSense = false;
				break;
		}
	}
}

void AEnemyBaseAIC::HandleSensed(AActor* Actor)
{
	if (Actor != UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)) return;
	
	if (GetCurrentState() == EAIState::Passive)
	{
		SetStateAsAttacking(Actor);
	}
}