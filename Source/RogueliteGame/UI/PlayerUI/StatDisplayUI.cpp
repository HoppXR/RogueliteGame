// Fill out your copyright notice in the Description page of Project Settings.


#include "StatDisplayUI.h"
#include "Components/TextBlock.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


void UStatDisplayUI::NativeConstruct()
{
	Super::NativeConstruct();
}

void UStatDisplayUI::UpdateStatDisplay(EPassiveUpgradeType UpgradeType,ABaseWeaponComp* CurWeapon)
{
	StatNameText->SetText(UEnum::GetDisplayValueAsText(UpgradeType));
	if (CurWeapon)
	{
		
		switch (UpgradeType)
		{
		case EPassiveUpgradeType::AttackDamage:
			StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%f"),CurWeapon->CurDamage)));
			break;
		case EPassiveUpgradeType::AttackSpeed:
			StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%f"),CurWeapon->CurAttackRate)));
			break;
		case EPassiveUpgradeType::ReloadSpeed:
			StatValueText->SetText(FText::FromString(FString::Printf(TEXT("Not Added %f"), CurWeapon-> CurDamage)));
			break;
		case EPassiveUpgradeType::MagazineSize:
			if (CurWeapon -> Implements<URangedWeaponInterface>())
			{
				StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%i"),Cast<ARangedWeaponComp>(CurWeapon)->CurMagSize)));
			}
			break;
		case EPassiveUpgradeType::ReserveAmmo:
			if (CurWeapon -> Implements<URangedWeaponInterface>())
			{
				StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%i"),Cast<ARangedWeaponComp>(CurWeapon)->MaxReserveAmmo)));
			}
			break;
		case EPassiveUpgradeType::CritRate:
			StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%f"),CurWeapon->CurCritRate)));
			break;
		case EPassiveUpgradeType::CritDamage:
			StatValueText->SetText(FText::FromString(FString::Printf(TEXT("%f"),CurWeapon->CurCritDamage)));
			break;
		default: 
			GEngine->AddOnScreenDebugMessage(-1,10.0f,FColor::Yellow,TEXT("Unknown Upgrade Type"));
		}
	}

}

