// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "Shotgun.generated.h"

UCLASS()
class ROGUELITEGAME_API AShotgun : public ARangedWeaponComp
{
	GENERATED_BODY()

public:
	AShotgun();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
