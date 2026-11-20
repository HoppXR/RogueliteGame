
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "BaseWeaponDataAsset.generated.h"

class UGameplayAbility;
enum class EWeaponType : uint8;
/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class ROGUELITEGAME_API UBaseWeaponDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Data")
	EWeaponType WeaponType;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Weapon Data")
	FName WeaponName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Data")
	float Damage;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Data")
	float AttackSpeed;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Weapon Base Data")
	float CritRate;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Weapon Base Data")
	float CritDamage;
	
	//Used to track position in DataBase 
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Data")
	int IndexVal;
	
	//Socket to attach to character model (prob hands)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Data")
	FName WeaponSocket;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category= "Weapon Data")
	UTexture2D* WeaponCursor; 
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Weapon Data")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;
	
	//This is the Level UP Curve Table, Set in Editor
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Data")
	FCurveTableRowHandle LevelUpCurve;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Weapon Base")
	TArray<EUpgradeType> RestrictedUpgradeTypes;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "Weapon Base")
	TMap<EUpgradeType,FRarityModiferValues> MaxUpgradeValues; 
};
