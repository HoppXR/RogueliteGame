
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "LevelUpHandler.generated.h"

//THis class handles all the code behind level ups
class APlayerCharacterBase;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLinkCurWeapon, ABaseWeaponComp*, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateUpgradeCards,FWeaponUpgradeData, UpgradeData, int , Selected);

UCLASS(Blueprintable, BlueprintType )
class ROGUELITEGAME_API ULevelUpHandler : public UActorComponent
{
	GENERATED_BODY()

public:
	ULevelUpHandler();
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, VisibleAnywhere, BlueprintReadOnly, Category = "Events")
	FLinkCurWeapon LinkCurWeapon;
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, VisibleAnywhere, BlueprintReadOnly, Category = "Events")
	FUpdateUpgradeCards UpdateUpgradeCards;
	
	UPROPERTY( VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacterBase* Owner; 
	
	UPROPERTY( VisibleAnywhere, BlueprintReadWrite)
	bool bLevelUpComplete;
	
protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void StartLevelUpProcess() ;
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void FinishLevelUpProcess();
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void LeveledUP() ;
};
