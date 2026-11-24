#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/Game/UpgradeSystem/UpgradeSystemStruct.h"
#include "RogueliteGame/Weapons/Data/Base/BaseWeaponDataAsset.h"
#include "BaseWeaponComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnExpGained, int, ExpGained);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelGained);

UENUM(BlueprintType) 
enum class EWeaponType : uint8
{
	Primary,
	Secondary,
	Melee
};
USTRUCT(BlueprintType, Blueprintable)
struct FCurWeaponStats
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName CurWeaponName;
	
	//Temp Static Mesh,Set in Editor (TO DO : SWITCH TO SKELETAL WHEN CREATED)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Data")
	UStaticMeshComponent* WeaponTempMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Data")
	USkeletalMeshComponent* WeaponMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Base")
	UBaseWeaponDataAsset* WeaponData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon Base")
	FWeaponUpgradeDataValues WeaponUpgradeData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	EWeaponType CurWeaponType;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurCritRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurCritDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurAttackRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName CurWeaponSocket;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	AActor* CurWeaponOwner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	int CurWeaponLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float CurWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float PreviousWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float CurExpForNextLevel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	FCurveTableRowHandle CurLevelUpCurve;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Weapon Upgrades")
	TArray<EPassiveUpgradeType> CurRestrictedUpgradeTypes;
	
};

UCLASS()
class ROGUELITEGAME_API ABaseWeaponComp : public AActor
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
public:
	ABaseWeaponComp();
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnExpGained FOnExpGained;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnLevelGained FOnLevelGained;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName CurWeaponName;
	
	//Temp Static Mesh,Set in Editor (TO DO : SWITCH TO SKELETAL WHEN CREATED)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Data")
	UStaticMeshComponent* WeaponTempMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Data")
	USkeletalMeshComponent* WeaponMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Weapon Base")
	UBaseWeaponDataAsset* WeaponData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon Base")
	FWeaponUpgradeDataValues WeaponUpgradeData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	EWeaponType CurWeaponType;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurCritRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurCritDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurAttackRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName CurWeaponSocket;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	AActor* CurWeaponOwner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	int CurWeaponLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float CurWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float PreviousWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	float CurExpForNextLevel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Exp")
	FCurveTableRowHandle CurLevelUpCurve;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Weapon Upgrades")
	TArray<EPassiveUpgradeType> CurRestrictedUpgradeTypes;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly, Category = "Weapon Upgrades")
	FCurWeaponStats  CurWeaponStats;
	
	
	UFUNCTION()
	void OnExpGained(int ExpGained);
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual bool HasLeveled();
	
	virtual void SetExpForCurrentLevel();
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual void SetUpData();
	
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	float CheckForCrit();
	
	
	
};
