
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Bases/MeleeWeaponComp.h"
#include "Sword.generated.h"

UCLASS()
class ROGUELITEGAME_API ASword : public AMeleeWeaponComp
{
	GENERATED_BODY()

public:
	ASword();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
};
