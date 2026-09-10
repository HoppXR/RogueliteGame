// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PooledActor.generated.h"

UCLASS()
class ROGUELITEGAME_API APooledActor : public AActor
{
	GENERATED_BODY()

public:
	APooledActor();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool InUse;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float LifeSpan;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FTimerHandle LifeSpanTimer;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
	virtual void SetInUse(bool InUse);
	
	void ReturnToPool();
};
