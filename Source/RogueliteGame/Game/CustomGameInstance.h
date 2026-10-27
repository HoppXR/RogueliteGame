#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "CustomGameInstance.generated.h"

class AObjectPoolManager;
class AUpgradeSystemManager;

UCLASS()
class ROGUELITEGAME_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	UCustomGameInstance();

private:
	UPROPERTY(VisibleAnywhere)
	APlayerCharacterBase* MainPlayer;


public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AObjectPoolManager> ObjectPoolManagerClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	AObjectPoolManager* ObjectPoolManagerRef;
	
	static inline UCustomGameInstance* CustomGameInstance;
	
	UFUNCTION(BlueprintCallable)
	static UCustomGameInstance* GetCustomGameInstance();
	
	UFUNCTION(BlueprintCallable)
	static AObjectPoolManager* GetPoolManager();

	UFUNCTION(BlueprintCallable)
	static APlayerCharacterBase* GetMainPlayer();

	UFUNCTION(BlueprintCallable)
	static AUpgradeSystemManager* GetUpgradeSystemManager();

	
	UFUNCTION()
	void SetMainPlayer(APlayerCharacterBase* TargetCharacter);
	
	void Init() override;
	
};
