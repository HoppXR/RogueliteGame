#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ShapeComponent.h"
#include "EnemyHitZoneBase.generated.h"

UCLASS()
class ROGUELITEGAME_API AEnemyHitZoneBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AEnemyHitZoneBase();
	
	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* HitZoneIndicatorMesh;
	
	/** Not created in base class, Make sure to create in children classes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UShapeComponent* HitZoneCollision;
	
	UFUNCTION(BlueprintCallable)
	virtual void ApplyDamage();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageDelayTime = 1.f;
	
	FTimerHandle DamageTimerHandle;
};
