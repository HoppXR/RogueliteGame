// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PooledActor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Projectile.generated.h"

UCLASS()
class ROGUELITEGAME_API AProjectile : public APooledActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AProjectile();
	
	// Variables Begin
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Bullet")
	float BulletSpeed;
	
	
	// Functions Begin
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void SetInUse(bool bInUse) override;
};
