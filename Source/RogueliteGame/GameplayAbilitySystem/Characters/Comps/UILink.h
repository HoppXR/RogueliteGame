
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/UI/LevelUpUI.h"
#include "UILink.generated.h"



UCLASS(Blueprintable)
class ROGUELITEGAME_API UUILink : public UActorComponent
{
	GENERATED_BODY()

public:
	UUILink();

	UPROPERTY(Blueprintable, VisibleAnywhere,BlueprintReadWrite)
	ULevelUpUI* LevelUpUI;
	
	
	
protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
