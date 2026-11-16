#pragma once

#include "CoreMinimal.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/BoxComponent.h"
#include "RogueliteGame/Game/ObjectPool/PooledActor.h"
#include "RogueliteGame/HealthSystem/HealthSystemTypes.h"
#include "ProjectileBase.generated.h"



UCLASS()
class ROGUELITEGAME_API AProjectileBase : public APooledActor
{
	GENERATED_BODY()
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSetProjectileDamage, FDamageInfo, DamageInfo);
public:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	AProjectileBase();
	
	FSetProjectileDamage SetProjectileDamage;
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void SetDamage(FDamageInfo  DamageInfo);
	
	FDamageInfo ProjectileDamageInfo;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProjectileMovementComponent* ProjectileMovement;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxCollider;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ProjectileSpeed = 600.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GravityScale = 0.f;
};
