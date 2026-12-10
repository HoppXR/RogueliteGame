// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponStatsUI.h"

#include "StatDisplayUI.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"

void UWeaponStatsUI::NativeConstruct()
{
	Super::NativeConstruct();
	UCustomGameInstance::GetMainPlayer()->UpdateStatsDisplay.AddUniqueDynamic(this, &UWeaponStatsUI::UpdateDisplaySlots);
	UCustomGameInstance::GetMainPlayer()->UILink->SetUpStatDisplay.AddUObject(this,&UWeaponStatsUI::SetUpDisplaySlots);
	UCustomGameInstance::GetMainPlayer()->UILink->UpdateAllDisplays.AddUObject(this,&UWeaponStatsUI::UpdateAllDisplays);

}
void UWeaponStatsUI::SetUpDisplaySlots_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1,10.0f,FColor::Yellow,TEXT("Unknown Upgrade Type"));
}

void UWeaponStatsUI::UpdateDisplaySlots(EPassiveUpgradeType UpgradeType,ABaseWeaponComp* CurWeapon)
{
	StatDisplays[UpgradeType]->UpdateStatDisplay(UpgradeType,CurWeapon);
}

void UWeaponStatsUI::UpdateAllDisplays(ABaseWeaponComp* CurWeapon)
{
	if (IsValid(StatDisplays[EPassiveUpgradeType::AttackDamage]))
	{
		for (auto Display : StatDisplays)
		{
			Display.Value->UpdateStatDisplay(Display.Key,CurWeapon);
		}
	}
}
