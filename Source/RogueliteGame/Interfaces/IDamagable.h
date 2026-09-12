
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IDamagable.generated.h"

UINTERFACE()
class UIDamagable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ROGUELITEGAME_API IIDamagable
{
	GENERATED_BODY()

public:
	 void TakeDamage(float Damage);
	
	 void Die();
	
};
