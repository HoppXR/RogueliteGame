
#pragma once

#include "CoreMinimal.h"
#include "ObjectPool.h"
#include "PooledActor.h"
#include "GameFramework/Actor.h"
#include "ObjectPoolManager.generated.h"

UCLASS(Blueprintable)
class ROGUELITEGAME_API AObjectPoolManager : public AActor
{
	GENERATED_BODY()

public:
	AObjectPoolManager();

protected:
	virtual void BeginPlay() override;
	
public:
	
	UPROPERTY(BlueprintReadOnly)
	TArray<TObjectPtr<UObjectPool>> CachedPools;
	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<UObjectPool> BulletPool;
	
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable)
	UObjectPool* FindObjectPool(TSubclassOf<APooledActor> TargetClass);
};
