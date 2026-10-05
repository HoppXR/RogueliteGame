#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "HealthBarWidget.generated.h"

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
	}
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressBar* HealthBar;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressBar* DamageChunkBar;
	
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
	
	UFUNCTION()
	void InterpolateHealth();
	
	UFUNCTION()
	void OnDamageChunkDelayFinished();
	
	UFUNCTION()
	void InterpolateDamageChunk();
};
