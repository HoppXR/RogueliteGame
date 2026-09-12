

#include "UILink.h"


UUILink::UUILink()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UUILink::BeginPlay()
{
	Super::BeginPlay();
}

void UUILink::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

