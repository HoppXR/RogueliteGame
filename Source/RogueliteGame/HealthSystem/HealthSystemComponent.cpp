#include "HealthSystemComponent.h"

UHealthSystemComponent::UHealthSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthSystemComponent::Heal(float HealAmount, AActor* Healer)
{
	if (bIsDead) return;

	CurrentHealth = FMath::Clamp(CurrentHealth + HealAmount, 0.f, MaxHealth);
	OnHealReceived.Broadcast(CurrentHealth, Healer);
}

bool UHealthSystemComponent::TakeDamage(FDamageInfo DamageInfo)
{
	if (bIsDead) return false;
	
	if ((bIsBlocking && DamageInfo.bCanBeBlocked) || (bIsInvulnerable && !DamageInfo.bShouldDamageInvulnerable))
	{
		OnDamageAvoided.Broadcast(DamageInfo);
		return false;
	}
	
	/** health calculation, just commenting so it is easy to see */
	CurrentHealth = FMath::Clamp(CurrentHealth - DamageInfo.DamageAmount, 0.f, MaxHealth);
	OnDamageTaken.Broadcast(DamageInfo);
	
	if (CurrentHealth <= 0.f)
	{
		bIsDead = true;
		OnDeath.Broadcast();
	}
	
	return true;
}

void UHealthSystemComponent::SetStartingHealth(float StartingHealth)
{
	MaxHealth = StartingHealth;
	CurrentHealth = StartingHealth;
}
