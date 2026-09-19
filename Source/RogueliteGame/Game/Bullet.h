// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile.h"
#include "Components/BoxComponent.h"
#include "Bullet.generated.h"

UCLASS()
class ROGUELITEGAME_API ABullet : public AProjectile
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
