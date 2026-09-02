#include "EQC_AttackTarget.h"

#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "RogueliteGame/Enemy/AI/EnemyBaseAIC.h"

void UEQC_AttackTarget::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
#if !UE_BUILD_SHIPPING
	// change boolean for debugging
	bool bIsDebug = false;
	if (bIsDebug)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, TEXT("Texting"));
		}
	
		AActor* TestingActor = UGameplayStatics::GetActorOfClass(QueryInstance.Owner.Get(), APlayerState::StaticClass());
		if (TestingActor)
		{
			UEnvQueryItemType_Actor::SetContextHelper(ContextData, TestingActor);
		}
	}
#endif
	
	AEnemyBaseAIC* EnemyAIC = Cast<AEnemyBaseAIC>(QueryInstance.Owner.Get());
	
	// safety check if AI Controller is not the one calling
	if (!EnemyAIC)
	{
		if (APawn* Pawn = Cast<APawn>(QueryInstance.Owner.Get()))
		{
			EnemyAIC = Cast<AEnemyBaseAIC>(Pawn->GetController());
		}
	}
	
	if (EnemyAIC)
	{
		AActor* ResultingActor = EnemyAIC->AttackTarget;
		UEnvQueryItemType_Actor::SetContextHelper(ContextData, ResultingActor);
	}
}
