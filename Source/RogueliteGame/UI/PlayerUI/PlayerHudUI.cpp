

#include "PlayerHudUI.h"

#include "WeaponStatsUI.h"
#include "Components/CanvasPanel.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "RogueliteGame/Game/CustomGameInstance.h"


void UPlayerHudUI::NativeConstruct()
{
	Super::NativeConstruct();
	SelectionBlocks = {SelectionBlock_1, SelectionBlock_2, SelectionBlock_3};

	UCustomGameInstance::GetMainPlayer()->UpdateAmmo.AddUObject(this,&UPlayerHudUI::UpdateAmmoCounterText);
	UCustomGameInstance::GetMainPlayer()->UILink->ShowStatsDisplay.AddUObject(this,&UPlayerHudUI::ShowStatsDisplay);
	UCustomGameInstance::GetMainPlayer()->UILink->UpdateEquippedHighlight.AddUObject(this,&UPlayerHudUI::UpdateEquippedWeaponHighlight);
	UCustomGameInstance::GetMainPlayer()->UILink->UpdateExpBar.AddUObject(this,&UPlayerHudUI::UpdateExpBar);
	UCustomGameInstance::GetMainPlayer()->UILink->UpdateHealthBar.AddUObject(this,&UPlayerHudUI::UpdateHealthBar);
	UCustomGameInstance::GetMainPlayer()->UILink->ShowAmmoCounterText.AddUObject(this,&UPlayerHudUI::ShowAmmoCounterText);
}

void UPlayerHudUI::UpdateAmmoCounterText(bool bHasInfReserves,int NewCurAmmo, int NewReserveAmmo)
{
	if (!CurAmmoText || !ReserveAmmoText)
	{
		return;
	}
	if (!bHasInfReserves)
	{
		
		CurAmmoText->SetText(FText::AsNumber(NewCurAmmo));
		ReserveAmmoText->SetText(FText::AsNumber(NewReserveAmmo));
	}
	else
	{
		CurAmmoText->SetText(FText::AsNumber(NewCurAmmo));
		ReserveAmmoText -> SetText(FText::FromString(TEXT("∞")));
	}
}

void UPlayerHudUI::UpdateEquippedWeaponHighlight(int EquippedWeapon, bool bIsUnEquipping)
{
	if (SelectionBlocks[EquippedWeapon])
	{
		SelectionBlocks[EquippedWeapon]->SetColorAndOpacity(FLinearColor(1.0f,0.871f,0.0f, 0.66));
		if (bIsUnEquipping)
		{
			SelectionBlocks[EquippedWeapon]->SetColorAndOpacity(FLinearColor(0.0f,0.0f,0.0f, 0.278));
		}
	}
}

void UPlayerHudUI::ShowAmmoCounterText(bool bIsVisible)
{
	ESlateVisibility SlateVisibility = ESlateVisibility::Collapsed;
	if (bIsVisible)
	{
		SlateVisibility = ESlateVisibility::Visible;
	}
	if (!CurAmmoText || !ReserveAmmoText ) return;
	CurAmmoText->SetVisibility(SlateVisibility);
	ReserveAmmoText->SetVisibility(SlateVisibility);
}

void UPlayerHudUI::UpdateExpBar(float CurExp, float ExpForNextLevel)
{
	if (UCustomGameInstance::GetMainPlayer() == nullptr) return;
	if (UCustomGameInstance::GetMainPlayer()->WeaponsManager == nullptr) return;
	if (UCustomGameInstance::GetMainPlayer()->ReturnCurWeapon()== nullptr) return;
	float CurPercent = FMath::GetRangePct(UCustomGameInstance::GetMainPlayer()->ReturnCurWeapon()->PreviousWeaponExp, ExpForNextLevel, CurExp);
	PlayerLevelText->SetText(FText::AsNumber(UCustomGameInstance::GetMainPlayer()->ReturnCurWeapon()->CurWeaponLevel));
	ExpProgressText->SetText(FText::Format(NSLOCTEXT("Game", "ExpProgress", "{0} / {1}") , CurExp, ExpForNextLevel));
	if (CurPercent == 1)
	{
		CurPercent = 0;
	}
	ExpBar->SetPercent(CurPercent);
	
}

void UPlayerHudUI::UpdateHealthBar(float CurHealth, float CurMaxHealth)
{
	HealthNumber->SetText(FText::Format(NSLOCTEXT("Game", "CurrentHealth", "{0} / {1}") , CurHealth, CurMaxHealth));
	HealthBar->SetPercent(CurHealth / CurMaxHealth);
}

void UPlayerHudUI::ShowStatsDisplay(bool bIsVisible)
{
	ESlateVisibility bIsHidden = ESlateVisibility::Collapsed;

	if (bIsVisible)
	{
		bIsHidden = ESlateVisibility::Visible;
		for (auto PassiveUpgrade : TEnumRange<EPassiveUpgradeType>())
		{
			UCustomGameInstance::GetMainPlayer()->UpdateStatsDisplay.Broadcast(PassiveUpgrade,UCustomGameInstance::GetMainPlayer()->ReturnCurWeapon());
		}
	}
	WeaponStatsUI -> SetVisibility(bIsHidden);
}

void UPlayerHudUI::UpdateAllDisplays(ABaseWeaponComp* CurWeapon)
{
	WeaponStatsUI->UpdateAllDisplays(CurWeapon);
}





