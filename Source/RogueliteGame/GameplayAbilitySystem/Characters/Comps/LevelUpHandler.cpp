#include "LevelUpHandler.h"


ULevelUpHandler::ULevelUpHandler()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void ULevelUpHandler::BeginPlay()
{
	Super::BeginPlay();
}


void ULevelUpHandler::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}
