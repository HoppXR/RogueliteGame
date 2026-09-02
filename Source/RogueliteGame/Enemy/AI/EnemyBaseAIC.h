#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyEnums.h"
#include "EnemyBaseAIC.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyBaseAIC : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyBaseAIC();
	
	UPROPERTY()
	AActor* AttackTarget;
	
protected:
	virtual void OnPossess(APawn* Pawn) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UAIPerceptionComponent* AIPerception;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBehaviorTree* BTAsset;
	
	UFUNCTION()
	void HandleOnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);
	
	// State Handling Functions
	UFUNCTION()
	EAIState GetCurrentState();
	
	UFUNCTION()
	void SetStateAsPassive();
	
	UFUNCTION()
	void SetStateAsAttacking(AActor* Actor);
	
	UFUNCTION()
	void SetStateAsDead();
	
	UFUNCTION()
	void SetStateAsFrozen();
	
	// AI Senses
	UFUNCTION()
	void CanSenseActor(AActor* Actor, EAISense Sense, bool& OutCanSense);
	
	UFUNCTION()
	void HandleSensed(AActor* Actor);

private:
	UPROPERTY()
	float AttackRadius;
	
	UPROPERTY()
	float DefendRadius;
	
	UPROPERTY()
	FName AttackRadiusKeyName = "AttackRadius";
	
	UPROPERTY()
	FName DefendRadiusKeyName = "DefendRadius";
	
	UPROPERTY()
	FName PointOfInterestKeyName = "PointOfInterest";
	
	UPROPERTY()
	FName AttackTargetKeyName = "AttackTarget";
	
	UPROPERTY()
	FName StateKeyName = "State";
	
	UPROPERTY()
	bool bSensed = false;
};
