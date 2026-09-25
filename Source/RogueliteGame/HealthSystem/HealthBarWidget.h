#pragma once

#include "CoreMinimal.h"
#include "DamageableInterface.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

UCLASS()
class ROGUELITEGAME_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TScriptInterface<IDamageableInterface> DamageableActor;
	
	UFUNCTION(BlueprintCallable)
	float GetHealthPercent();
};
