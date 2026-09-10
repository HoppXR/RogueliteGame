// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "LevelUpHandler.generated.h"


class APlayerCharacterBase;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLinkCurWeapon, ABaseWeaponComp*, Weapon);

UCLASS(Blueprintable, BlueprintType )
class ROGUELITEGAME_API ULevelUpHandler : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	ULevelUpHandler();
	
	UPROPERTY(BlueprintAssignable, BlueprintCallable, VisibleAnywhere, BlueprintReadOnly, Category = "Events")
	FLinkCurWeapon LinkCurWeapon;

	UPROPERTY( VisibleAnywhere, BlueprintReadWrite)
	APlayerCharacterBase* Owner; 
	
	UPROPERTY( VisibleAnywhere, BlueprintReadWrite)
	bool bLevelUpComplete;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void StartLevelUpProcess() ;
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void FinishLevelUpProcess();
	
	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
	 void LeveledUP() ;
};
