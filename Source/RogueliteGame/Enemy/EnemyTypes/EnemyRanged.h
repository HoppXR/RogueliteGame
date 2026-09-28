#pragma once

#include "CoreMinimal.h"
#include "EnemyBase.h"
#include "RogueliteGame/Enemy/Damage/Projectiles/TempEnemyProjectileBase.h"
#include "EnemyRanged.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyRanged : public AEnemyBase
{
	GENERATED_BODY()
	
public:
	AEnemyRanged();
	
	virtual void DefaultAttack_Implementation() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ATempEnemyProjectileBase> ProjectileClass;
};
