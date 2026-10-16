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
	UCustomGameInstance::GetMainPlayer()->UpdateHoverObjCount.AddUniqueDynamic(this, &UUILink::UUILink::UpdateHoveredObjectCount);

	// create widget classes in here and bind delegates
}

void UUILink::BlockCursorChange_Implementation(bool bIsBlocking)
{
	bIsBlockingCursorChange = bIsBlocking;
}


void UUILink::UpdateAmmoUI(int NewCurAmmo, int NewReserveAmmo)
{
	PlayerHudUi->UpdateAmmoCounterText(NewCurAmmo, NewReserveAmmo);
}

void UUILink::ShowAmmoUI(bool bHide)
{
	PlayerHudUi->ShowAmmoUI(bHide);
}

void UUILink::ShowAmmoCounterText(bool bHide)
{
	PlayerHudUi->ShowAmmoCounterText(bHide);
}


void UUILink::UpdateHoveredObjectCount(bool bIsRemoving)
{
	if (bIsRemoving)
	{
		HoveredOverObjectCount--;
	}
	else
	{
		HoveredOverObjectCount++;
	}
}

void UUILink::UpdateEquippedHighlight(int EquippedHighlight, bool bIsUnEquipping)
{
	PlayerHudUi->UpdateEquippedWeaponHighlight(EquippedHighlight, bIsUnEquipping);
}

void UUILink::ChangeCrosshairSprite(UTexture2D* NewSprite)
{
	PlayerCrosshair->ChangeCrosshairSprite(NewSprite);
}

UTexture2D* UUILink::ReturnPreviousCrosshairSprite()
{
  return PlayerCrosshair->ReturnPreviousCrosshairSprite();
}

UTexture2D* UUILink::GetCrosshairSprite(FString SpriteName)
{
 return	PlayerCrosshair-> GetCrosshairSprite(SpriteName);
}





