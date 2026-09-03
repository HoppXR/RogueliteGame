// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "Pistol.generated.h"

UCLASS()
class ROGUELITEGAME_API APistol : public ARangedWeaponComp
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APistol();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
