// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ObjectPool.generated.h"


class APooledActor;

UCLASS(Blueprintable)
class ROGUELITEGAME_API UObjectPool : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UObjectPool();
	
	//Variables Begin  
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool" )
	TSubclassOf<APooledActor> PooledActor;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Pool")
	int PoolSize;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Pool")
	TArray<APooledActor*> ObjectPool;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool")
	float TimeToLive;
	 
	//Function Begin
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
	void InitPool();

	APooledActor* FindFirstAvailableActor();
	
	UFUNCTION(BlueprintCallable, Category = "ObjectPool")
	APooledActor* SpawnFromPool(FTransform SpawnTransform);
};
