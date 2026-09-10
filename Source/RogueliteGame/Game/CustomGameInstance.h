// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "CustomGameInstance.generated.h"
class APlayerCharacterBase;

/** wads */
UCLASS()
class ROGUELITEGAME_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	UCustomGameInstance();

public:
	UPROPERTY()
	APlayerCharacterBase* MainPlayer;

	static inline UCustomGameInstance* CustomGameInstance;
	
	
	UFUNCTION(BlueprintCallable)
	static UCustomGameInstance* GetCustomGameInstance();

	UFUNCTION(BlueprintCallable)
	static APlayerCharacterBase* GetMainPlayer();

	UFUNCTION()
	void SetMainPlayer(APlayerCharacterBase* TargetCharacter);
};

 