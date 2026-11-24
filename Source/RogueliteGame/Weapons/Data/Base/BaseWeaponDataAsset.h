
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
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Data")
	EWeaponType WeaponType;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapon Data")
	FName WeaponName;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Data")
	float Damage;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Data")
	float AttackSpeed;

	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category= "Weapon Base Data")
	float CritRate;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category= "Weapon Base Data")
	float CritDamage;
	
	//Used to track position in DataBase 
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Data")
	int IndexVal;
	
	//Socket to attach to character model (prob hands)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Data")
	FName WeaponSocket;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category= "Weapon Data")
	UTexture2D* WeaponCursor; 
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "Weapon Data")
	TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant;
	
	//This is the Level UP Curve Table, Set in Editor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Data")
	FCurveTableRowHandle LevelUpCurve;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapon Base")
	TArray<EPassiveUpgradeType> RestrictedUpgradeTypes;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly, Category = "Weapon Base")
	TMap<EPassiveUpgradeType,FRarityModiferValues> MaxUpgradeValues; 
};
