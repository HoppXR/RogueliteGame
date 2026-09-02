#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SplineComponent.h"
#include "PatrolRoute.generated.h"

UCLASS()
class ROGUELITEGAME_API APatrolRoute : public AActor
{
	GENERATED_BODY()
	
public:	
	APatrolRoute();
	
	UFUNCTION()
	FVector3d GetSplinePointAsWorldPosition() const;
	
	UFUNCTION()
	void IncrementPatrolRoute();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	USplineComponent* PatrolRoute;
	
	UPROPERTY()
	int32 PatrolIndex;
	
	UPROPERTY()
	int32 Direction;
};
