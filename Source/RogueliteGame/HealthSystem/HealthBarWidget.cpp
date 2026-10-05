#include "HealthBarWidget.h"
#include "DamageableInterface.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UHealthBarWidget::UpdateHealthBar(AActor* OwnerActor)
{
	if (!OwnerActor) return;

	TargetHealthPercent = IDamageableInterface::Execute_GetHealthPercentage(OwnerActor);
	
	// reset damage chunk bar timer so it stops updating when new damage is taken
	GetWorld()->GetTimerManager().ClearTimer(LerpDamageChunkTimerHandle);
	
	if (GetWorld()->GetTimerManager().IsTimerActive(LerpHealthTimerHandle)) return;
	
	const float TimePerFrame = 0.016f;
	GetWorld()->GetTimerManager().SetTimer(
		LerpHealthTimerHandle,
		this,
		&UHealthBarWidget::InterpolateHealth,
		TimePerFrame,
		true
	);
	
	FTimerHandle DelayTimerHandle;
	const float DelayTime = 0.4f;
	
	GetWorld()->GetTimerManager().SetTimer(
		DelayTimerHandle,
		this,
		&UHealthBarWidget::OnDamageChunkDelayFinished,
		DelayTime,
		false
	);
}

void UHealthBarWidget::InterpolateHealth()
{
	const float TimerDeltaTime = 0.016f; // 60 fps
	const float InterpSpeed = 10.0f;
	
	VisibleHealthPercent = FMath::FInterpTo(VisibleHealthPercent, TargetHealthPercent, TimerDeltaTime, InterpSpeed);
	
	HealthBar->SetPercent(VisibleHealthPercent);
	
	// stops timer once visible health value gets close enough to real value
	if (FMath::IsNearlyEqual(VisibleHealthPercent, TargetHealthPercent, 0.001f))
	{
		VisibleHealthPercent = TargetHealthPercent;
		HealthBar->SetPercent(VisibleHealthPercent);
		
		GetWorld()->GetTimerManager().ClearTimer(LerpHealthTimerHandle);
	}
}

void UHealthBarWidget::OnDamageChunkDelayFinished()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(LerpDamageChunkTimerHandle)) return;
	
	const float TimePerFrame = 0.016f;
	GetWorld()->GetTimerManager().SetTimer(
		LerpDamageChunkTimerHandle,
		this,
		&UHealthBarWidget::InterpolateDamageChunk,
		TimePerFrame,
		true
	);
}

void UHealthBarWidget::InterpolateDamageChunk()
{
	const float TimerDeltaTime = 0.016f; // 60 fps
	const float InterpSpeed = 7.0f;
	
	DamageChunkPercent = FMath::FInterpTo(DamageChunkPercent, VisibleHealthPercent, TimerDeltaTime, InterpSpeed);
	
	DamageChunkBar->SetPercent(DamageChunkPercent);
	
	if (FMath::IsNearlyEqual(DamageChunkPercent, VisibleHealthPercent, 0.001f))
	{
		DamageChunkPercent = VisibleHealthPercent;
		DamageChunkBar->SetPercent(DamageChunkPercent);
		
		GetWorld()->GetTimerManager().ClearTimer(LerpDamageChunkTimerHandle);
	}
}
