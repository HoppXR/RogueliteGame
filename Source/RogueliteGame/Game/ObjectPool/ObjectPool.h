
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ObjectPool.generated.h"


class APooledActor;

UCLASS(Blueprintable, BlueprintType)
class ROGUELITEGAME_API UObjectPool : public UActorComponent
{
	GENERATED_BODY()

public:
	UObjectPool();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool")
	TSubclassOf<APooledActor> PooledActor;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool")
	int PoolSize;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pool")
	TArray<APooledActor*> ObjectPool;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool")
	float TimeToLive;

	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	APooledActor* SpawnPoolObject();
	void InitPool();

	APooledActor* FindFirstAvailableActor();

	UFUNCTION(BlueprintCallable, Category = "ObjectPool")
	APooledActor* SpawnFromPool(FTransform SpawnTransform);
};
