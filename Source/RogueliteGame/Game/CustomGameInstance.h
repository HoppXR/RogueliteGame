
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "CustomGameInstance.generated.h"
class UBaseWeaponDataAsset;
class APlayerCharacterBase;

UCLASS()
class ROGUELITEGAME_API UCustomGameInstance : public UGameInstance
{
	GENERATED_BODY()
	UCustomGameInstance();

public:
	
	
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	APlayerCharacterBase* MainPlayer;

	static inline UCustomGameInstance* CustomGameInstance;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int FlatDamageModifer;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	int MultiplicativeDamageModifer;
	
	UFUNCTION(BlueprintCallable)
	static UCustomGameInstance* GetCustomGameInstance();

	UFUNCTION(BlueprintCallable)
	static APlayerCharacterBase* GetMainPlayer();

	UFUNCTION()
	void SetMainPlayer(APlayerCharacterBase* TargetCharacter);
	

private:
	
};
