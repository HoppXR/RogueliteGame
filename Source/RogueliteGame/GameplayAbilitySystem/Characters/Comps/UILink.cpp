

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

void UUILink::UpdateAmmoUI(int NewCurAmmo, int NewReserveAmmo)
{
	if (!PlayerHudUi -> AmmoCounterText)
	{
		GEngine->AddOnScreenDebugMessage(-1,1.0f, FColor::Green,"AmmoCounterText Null");
		return;
	}
	PlayerHudUi -> AmmoCounterText->SetText(FText::Format(NSLOCTEXT("Game", "AmmoCount", "{0} / {1}"),NewCurAmmo, NewReserveAmmo));
}




