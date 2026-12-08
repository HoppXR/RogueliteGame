
#pragma once

#include "CoreMinimal.h"
#include "ProjectileBase.h"
#include "Bullet.generated.h"

UCLASS()
class ROGUELITEGAME_API ABullet : public AProjectileBase
{
	GENERATED_BODY()

public:
	ABullet();
	
	UPROPERTY()
	UBoxComponent* Collider;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	virtual void SetInUse(bool bInUse) override;
};
