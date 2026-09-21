#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "TempEnemyProjectileBase.generated.h"

UCLASS()
class ROGUELITEGAME_API ATempEnemyProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:
	ATempEnemyProjectileBase();
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxCollider;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Speed = 600.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GravityScale = 0.f;
};