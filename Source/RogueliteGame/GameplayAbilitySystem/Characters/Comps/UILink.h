
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/UI/LevelUpUI.h"
#include "RogueliteGame/UI/PlayerHudUI.h"
#include "UILink.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateAmmoDelegate,int,NewCurAmmo,int,NewReserveAmmo);

//This class is to link UI to the player, all UI connected to the player should be found here 
UCLASS(Blueprintable)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	UUILink();

	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateAmmoDelegate UpdateAmmo;
	
	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	ULevelUpUI* LevelUpUI;

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	UPlayerHudUI* PlayerHudUi;
	
	
	
	
protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	
	UFUNCTION(BlueprintCallable)
	virtual void UpdateAmmoUI(int NewCurAmmo, int NewMaxAmmo);
};
