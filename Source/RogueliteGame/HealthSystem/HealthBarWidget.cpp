#include "HealthBarWidget.h"
#include "DamageableInterface.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UHealthBarWidget::UpdateHealthBar(AActor* OwnerActor)
{
	if (!OwnerActor) return;

	TargetHealthPercent = IDamageableInterface::Execute_GetHealthPercentage(OwnerActor);
	
	// reset damage chunk when damaged, so it stacks onto the existing damage chunk
	GetWorld()->GetTimerManager().ClearTimer(DelayTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(LerpDamageChunkTimerHandle);
	
	if (!GetWorld()->GetTimerManager().IsTimerActive(LerpHealthTimerHandle))
	{
		const float DeltaTime = GetWorld()->GetDeltaSeconds();
		GetWorld()->GetTimerManager().SetTimer(
			LerpHealthTimerHandle,
			this,
			&UHealthBarWidget::InterpolateHealth,
			DeltaTime,
			true
		);
	}
	
	GetWorld()->GetTimerManager().SetTimer(
		DelayTimerHandle,
		this,
		&UHealthBarWidget::OnDamageChunkDelayFinished,
		DamageChunkDelay,
		false
	);
}

void UHealthBarWidget::InterpolateHealth()
{
	FProgressBarInterpInfo VisibleHealthInterpInfo;
	VisibleHealthInterpInfo.CurrentPercent = VisibleHealthPercent;
	VisibleHealthInterpInfo.TargetPercent = TargetHealthPercent;
	VisibleHealthInterpInfo.LerpSpeed = VisibleHealthLerpSpeed;
	VisibleHealthInterpInfo.ProgressBar = HealthBar;
	VisibleHealthInterpInfo.LerpTimerHandle = LerpHealthTimerHandle;
	
	VisibleHealthPercent = InterpolateProgressBar(VisibleHealthInterpInfo);
}

void UHealthBarWidget::InterpolateDamageChunk()
{
	FProgressBarInterpInfo DamageChunkInterpInfo;
	DamageChunkInterpInfo.CurrentPercent = DamageChunkPercent;
	DamageChunkInterpInfo.TargetPercent = VisibleHealthPercent;
	DamageChunkInterpInfo.LerpSpeed = DamageChunkLerpSpeed;
	DamageChunkInterpInfo.ProgressBar = DamageChunkBar;
	DamageChunkInterpInfo.LerpTimerHandle = LerpDamageChunkTimerHandle;
	
	DamageChunkPercent = InterpolateProgressBar(DamageChunkInterpInfo);
}

void UHealthBarWidget::OnDamageChunkDelayFinished()
{
	if (GetWorld()->GetTimerManager().IsTimerActive(LerpDamageChunkTimerHandle)) return;
	
	const float DeltaTime = GetWorld()->GetDeltaSeconds();
	GetWorld()->GetTimerManager().SetTimer(
		LerpDamageChunkTimerHandle,
		this,
		&UHealthBarWidget::InterpolateDamageChunk,
		DeltaTime,
		true
	);
}

float UHealthBarWidget::InterpolateProgressBar(FProgressBarInterpInfo& InterpInfo)
{
	const float DeltaTime = GetWorld()->GetDeltaSeconds();
	float NewPercent = FMath::FInterpTo(InterpInfo.CurrentPercent, InterpInfo.TargetPercent, DeltaTime, InterpInfo.LerpSpeed);
	
	InterpInfo.ProgressBar->SetPercent(NewPercent);
	
	if (FMath::IsNearlyEqual(NewPercent, InterpInfo.TargetPercent, 0.001f))
	{
		NewPercent = InterpInfo.TargetPercent;
		InterpInfo.ProgressBar->SetPercent(NewPercent);
		
		GetWorld()->GetTimerManager().ClearTimer(InterpInfo.LerpTimerHandle);
	}
	
	return NewPercent;
}
