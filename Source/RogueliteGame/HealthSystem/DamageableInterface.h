#pragma once

#include "CoreMinimal.h"
#include "HealthSystemTypes.h"
#include "UObject/Interface.h"
#include "DamageableInterface.generated.h"

UINTERFACE(MinimalAPI)
class UDamageableInterface : public UInterface
{
	GENERATED_BODY()
};

class ROGUELITEGAME_API IDamageableInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	float GetCurrentHealth();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	float GetMaxHealth();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	float GetHealthPercentage();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool GetIsDead();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void Heal(float HealAmount, AActor* Healer);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	bool TakeDamage(FDamageInfo DamageInfo);
};
