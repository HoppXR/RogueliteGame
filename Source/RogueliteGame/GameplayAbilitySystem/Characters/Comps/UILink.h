
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/UI/LevelUpUI.h"
#include "RogueliteGame/UI/PlayerHudUI.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "UILink.generated.h"

//This class is to link UI to the player, all UI connected to the player should be found here 
UCLASS(Blueprintable)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	UUILink();
	
	virtual void BeginPlay() override;

protected:
	UPROPERTY()
	APlayerCharacterBase* Player;
	
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	ULevelUpUI* LevelUpUI;

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	UPlayerHudUI* PlayerHudUi;

public:
	UFUNCTION(BlueprintCallable)
	void UpdateAmmoUI(int NewCurAmmo, int NewReserveAmmo);
	
	UFUNCTION(BlueprintCallable)
	void HideAmmoUI(bool bHide);
};
