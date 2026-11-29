#include "UILink.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/UI/PlayerUI/CrosshairWidget.h"
#include "RogueliteGame/UI/PlayerUI/PlayerHudUI.h"
#include "RogueliteGame/UI/PlayerUI/PlayerPauseMenu.h"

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


void UUILink::UpdateAmmoUI(bool HasInfReserves,int NewCurAmmo, int NewReserveAmmo)
{
	PlayerHudUi->UpdateAmmoCounterText(HasInfReserves,NewCurAmmo, NewReserveAmmo);
}

void UUILink::ShowAmmoUI(bool bIsVisible)
{
	PlayerHudUi->ShowAmmoUI(bIsVisible);
}

void UUILink::ShowAmmoCounterText(bool bIsVisible)
{
	PlayerHudUi->ShowAmmoCounterText(bIsVisible);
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

void UUILink::SetCrosshairSprite()
{
	PlayerCrosshair->SetCrosshairSprite();
}

void UUILink::ChangeCrosshairSprite(UTexture2D* NewSprite, bool bShouldBeStored)
{
	PlayerCrosshair->ChangeCrosshairSprite(NewSprite,bShouldBeStored);
}

UTexture2D* UUILink::ReturnPreviousCrosshairSprite()
{
  return PlayerCrosshair->ReturnPreviousCrosshairSprite();
}

UTexture2D* UUILink::GetCrosshairSprite(FString SpriteName)
{
 return	PlayerCrosshair-> GetCrosshairSprite(SpriteName);
}

void UUILink::UpdateExpBar(float CurExp, float ExpForNextLevel)
{
	PlayerHudUi->UpdateExpBar(CurExp, ExpForNextLevel);
}

void UUILink::UpdateHealthBar(float CurHealth, float CurMaxHealth)
{
	PlayerHudUi->UpdateHealthBar(CurHealth, CurMaxHealth);
}

void UUILink::ShowPauseMenu(bool bHide)
{
	PlayerPauseMenu -> ShowPauseMenu(bHide);
}





