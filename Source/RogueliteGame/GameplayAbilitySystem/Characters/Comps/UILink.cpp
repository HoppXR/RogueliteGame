#include "UILink.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/UI/PlayerUI/CrosshairWidget.h"
#include "RogueliteGame/UI/PlayerUI/PlayerHudUI.h"
#include "RogueliteGame/UI/PlayerUI/PlayerPauseMenu.h"
#include "RogueliteGame/UI/PlayerUI/WeaponStatsUI.h"

UUILink::UUILink()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UUILink::BeginPlay()
{
	Super::BeginPlay();
	
	UCustomGameInstance::GetMainPlayer()->UpdateHoverObjCount.AddUniqueDynamic(this, &UUILink::UpdateHoveredObjectCount);

	// create widget classes in here and bind delegates
}

ULevelUpUI* UUILink::ReturnLevelUpUI()
{
	return PlayerHudUi->LevelUpUI;
}

UPlayerHudUI* UUILink::ReturnPlayerHudUi()
{
	return PlayerHudUi;
}

UCrosshairWidget* UUILink::ReturnCrosshairWidget()
{
	return PlayerCrosshair;
}

UPlayerPauseMenu* UUILink::ReturnPlayerPauseMenu()
{
	return PlayerPauseMenu;
}


void UUILink::BlockCursorChange_Implementation(bool bIsBlocking)
{
	bIsBlockingCursorChange = bIsBlocking;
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










