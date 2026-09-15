#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "RogueliteGame/Enemy/Damage/Projectiles/EnemyProjectileBase.h"
#include "EnemyRanged.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyRanged : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AEnemyRanged();
	
	virtual void DefaultAttack() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AEnemyProjectileBase> ProjectileClass;
};
