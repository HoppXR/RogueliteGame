// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "CustomGameInstance.generated.h"

/**
 * 
 */



UCLASS()
class ROGUELITEGAME_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	UCustomGameInstance();
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player")
	APlayerCharacterBase* MainPlayer; 
	
	
protected:
	
	
	
public:	
	UFUNCTION(BlueprintCallable, Category = "Game Instance")
	UCustomGameInstance* Return();
	 
};

 