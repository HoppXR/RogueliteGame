#include "PatrolRoute.h"

APatrolRoute::APatrolRoute()
{
	PrimaryActorTick.bCanEverTick = false;
	PatrolRoute = CreateDefaultSubobject<USplineComponent>(TEXT("PatrolRoute"));
}

FVector3d APatrolRoute::GetSplinePointAsWorldPosition() const
{
	return PatrolRoute->GetLocationAtSplinePoint(PatrolIndex, ESplineCoordinateSpace::World);
}

void APatrolRoute::IncrementPatrolRoute()
{
	PatrolIndex = PatrolIndex + Direction;
	if (PatrolIndex == PatrolRoute->GetNumberOfSplinePoints() - 1)
	{
		Direction = -1;
	}
	else if (PatrolIndex == 0)
	{
		Direction = 1;
	}
}
