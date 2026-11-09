#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "HealthBarWidget.generated.h"

USTRUCT(BlueprintType)
struct FProgressBarInterpInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	UProgressBar* ProgressBar = nullptr;
	
	UPROPERTY()
	float CurrentPercent = 0.0f;
	
	UPROPERTY()
	float TargetPercent = 0.0f;
	
	UPROPERTY()
	float LerpSpeed = 0.0f;
	
	UPROPERTY()
	FTimerHandle LerpTimerHandle;
};

UCLASS()
class ROGUELITEGAME_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealthBar(AActor* OwnerActor);
	
	UFUNCTION(BlueprintCallable)
	void InitHealthPercent(float NewHealthPercent)
	{
		VisibleHealthPercent = NewHealthPercent;
		DamageChunkPercent = NewHealthPercent;
		
		HealthBar->SetPercent(VisibleHealthPercent);
		DamageChunkBar->SetPercent(DamageChunkPercent);
	}
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressBar* HealthBar;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressBar* DamageChunkBar;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float VisibleHealthLerpSpeed = 12.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageChunkLerpSpeed = 6.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageChunkDelay = 0.5f;
	
	UPROPERTY()
	float TargetHealthPercent;
	
	UPROPERTY()
	float VisibleHealthPercent;
	
	UPROPERTY()
	float DamageChunkPercent;
	
	UPROPERTY()
	FTimerHandle LerpHealthTimerHandle;
	
	UPROPERTY()
	FTimerHandle LerpDamageChunkTimerHandle;
	
	UPROPERTY()
	FTimerHandle DelayTimerHandle;
	
	UFUNCTION()
	void InterpolateHealth();
	
	UFUNCTION()
	void InterpolateDamageChunk();
	
	UFUNCTION()
	void OnDamageChunkDelayFinished();
	
	UFUNCTION()
	float InterpolateProgressBar(FProgressBarInterpInfo& InterpInfo);
};
