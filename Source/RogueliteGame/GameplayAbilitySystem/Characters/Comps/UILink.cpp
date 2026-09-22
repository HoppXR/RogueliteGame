#include "UILink.h"
#include "RogueliteGame/Game/CustomGameInstance.h"

UUILink::UUILink()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UUILink::BeginPlay()
{
	Super::BeginPlay();
	
	UCustomGameInstance::GetMainPlayer()->UpdateAmmo.AddUniqueDynamic(this, &UUILink::UpdateAmmoUI);
	
	// create widget classes in here and bind delegates
}

void UUILink::UpdateAmmoUI(int NewCurAmmo, int NewReserveAmmo)
{
	PlayerHudUi->UpdateAmmoCounterText(NewCurAmmo, NewReserveAmmo);
}

void UUILink::HideAmmoUI(bool bHide)
{
	PlayerHudUi->HideAmmoUI(bHide);
}

void UUILink::UpdateWeaponName(FName NewName)
{
	PlayerHudUi->UpdateNameText(NewName);
}





