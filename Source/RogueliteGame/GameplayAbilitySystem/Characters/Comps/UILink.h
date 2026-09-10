// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/UI/LevelUpUI.h"
#include "UILink.generated.h"



UCLASS(Blueprintable)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UUILink();

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	ULevelUpUI* LevelUpUI;
	
	
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
