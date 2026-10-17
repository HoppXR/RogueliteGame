#pragma once

#include "CoreMinimal.h"
#include "HealthSystemTypes.h"
#include "Components/ActorComponent.h"
#include "HealthSystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageTaken, FDamageInfo, DamageInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamageAvoided, FDamageInfo, DamageInfo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealReceived, float, HealAmount, AActor*, Healer);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ROGUELITEGAME_API UHealthSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHealthSystemComponent();
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnDamageTaken OnDamageTaken;
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnDamageAvoided OnDamageAvoided;
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnHealReceived OnHealReceived;
	
	UPROPERTY(EditAnywhere, Category = "HealthSystem|Properties")
	float MaxHealth = 100.f;
	
	UFUNCTION(BlueprintCallable)
	void Heal(float HealAmount, AActor* Healer);
	
	UFUNCTION(BlueprintCallable)
	bool TakeDamage(FDamageInfo DamageInfo);
	
	// getters
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	float GetCurrentHealth() { return CurrentHealth; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	float GetMaxHealth() { return MaxHealth; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	float GetHealthPercentage() { return FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f); }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	bool GetIsDead() { return bIsDead; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	bool GetIsInvulnerable() { return bIsInvulnerable; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	bool GetIsBlocking() { return bIsBlocking; }
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "HealthSystem|Getters")
	bool GetIsInterruptable() { return bIsInterruptable; }

	// setters
	UFUNCTION(BlueprintCallable, Category = "HealthSystem|Setters")
	void SetIsInvulnerable(bool NewInvulnerable) { bIsInvulnerable = NewInvulnerable; }
	
	UFUNCTION(BlueprintCallable, Category = "HealthSystem|Setters")
	void SetIsInterruptable(bool NewInterruptable) { bIsInterruptable = NewInterruptable; }
	
	UFUNCTION(BlueprintCallable, Category = "HealthSystem|Setters")
	void SetIsBlocking(bool NewBlocking) { bIsBlocking = NewBlocking; }
	
	UFUNCTION(BlueprintCallable, Category = "HealthSystem|Setters")
	void SetStartingHealth(float StartingHealth);
	
private:
	UPROPERTY()
	float CurrentHealth = MaxHealth;
	
	UPROPERTY()
	bool bIsInvulnerable = false;
	
	UPROPERTY()
	bool bIsDead = false;
	
	UPROPERTY()
	bool bIsInterruptable = false;
	
	UPROPERTY()
	bool bIsBlocking = false;
};
