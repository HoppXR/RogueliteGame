#pragma once

#include "CoreMinimal.h"
#include "DamageableInterface.h"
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
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UProgressBar* HealthBar;
};
