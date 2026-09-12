
#pragma once

#include "CoreMinimal.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "Pistol.generated.h"

UCLASS()
class ROGUELITEGAME_API APistol : public ARangedWeaponComp
{
	GENERATED_BODY()

public:
	APistol();

protected:
	
	virtual void BeginPlay() override;

public:
	
	virtual void Tick(float DeltaTime) override;
};
