#include "HealthSystemComponent.h"

UHealthSystemComponent::UHealthSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

float UHealthSystemComponent::Heal(float HealAmount)
{
	if (bIsDead) return 0.f;
	
	Health += HealAmount;
	float NewHealth = FMath::Clamp(Health, 0.f, MaxHealth);
	
	return NewHealth;
}

bool UHealthSystemComponent::TakeDamage(FDamageInfo DamageInfo)
{
	if (bIsDead || bIsInvulnerable && !DamageInfo.bShouldDamageInvulnerable) return false;
	
	if (bIsBlocking && DamageInfo.bCanBeBlocked)
	{
		OnBlocked.Broadcast(DamageInfo.bCanBeParried);
		return false;
	}
	
	/** health calculation, just commenting so it is easy to see */
	Health -= DamageInfo.DamageAmount;
	
	if (Health <= 0.f)
	{
		bIsDead = true;
		OnDeath.Broadcast();
	}
	
	if (bIsInterruptable || DamageInfo.bShouldForceInterrupt)
	{
		OnInterrupt.Broadcast(DamageInfo.DamageResponse);
	}
	
	return true;
}
