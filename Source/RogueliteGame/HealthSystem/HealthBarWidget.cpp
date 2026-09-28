#include "HealthBarWidget.h"

void UHealthBarWidget::UpdateHealthBar(AActor* OwnerActor)
{
	if (!OwnerActor) return;
	
	float MaxHealth = IDamageableInterface::Execute_GetMaxHealth(OwnerActor);
	float CurrentHealth = IDamageableInterface::Execute_GetCurrentHealth(OwnerActor);
	
	if (HealthBar)
	{
		HealthBar->SetPercent(CurrentHealth / MaxHealth);
	}
}
