#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "RogueliteGame/Enemy/Damage/HitZones/EnemyHitZoneBase.h"
#include "EnemyMelee.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyMelee : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AEnemyMelee();
	
	virtual void DefaultAttack_Implementation() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AEnemyHitZoneBase> AttackHitZone;
	
	UFUNCTION()
	void OnAttackCompleted(AActor* DestroyedActor);
};
