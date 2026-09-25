#include "HealthBarWidget.h"

float UHealthBarWidget::GetHealthPercent()
{
	float MaxHealth = DamageableActor->GetMaxHealth();
	float CurrentHealth = DamageableActor->GetCurrentHealth();
	
	return CurrentHealth / MaxHealth;
}
