#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "CustomGameInstance.generated.h"

class AUpgradeSystemManager;

UCLASS()
class ROGUELITEGAME_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	UCustomGameInstance();

public:
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	APlayerCharacterBase* MainPlayer;

	static inline UCustomGameInstance* CustomGameInstance;
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float FlatDamageModifer;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	float MultiplicativeDamageModifer;
	
	UFUNCTION(BlueprintCallable)
	static UCustomGameInstance* GetCustomGameInstance();
	
	UFUNCTION(BlueprintCallable)
	static AObjectPoolManager* GetPoolManager();

	UFUNCTION(BlueprintCallable)
	static APlayerCharacterBase* GetMainPlayer();

	UFUNCTION(BlueprintCallable)
	static  AUpgradeSystemManager* GetUpgradeSystemManager();

	
	UFUNCTION()
	void SetMainPlayer(APlayerCharacterBase* TargetCharacter);
};
