
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/Weapons/Data/Base/BaseWeaponDataAsset.h"
#include "BaseWeaponComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnExpGained, int, ExpGained);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelGained);

UENUM(BlueprintType) 
enum class EWeaponType : uint8
{
	Primary UMETA(DisplayName = "Primary"),
	Secondary UMETA(DisplayName = "Secondary"),
	Melee UMETA(DisplayName = "Melee"),
};
UCLASS(meta = (PrioritizeCategories = "WeaponBase"))
class ROGUELITEGAME_API ABaseWeaponComp : public AActor
{
	
	GENERATED_BODY()

public:
	ABaseWeaponComp();
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnExpGained FOnExpGained;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnLevelGained FOnLevelGained;
	
	//Temp Static Mesh,Set in Editor (TO DO : SWITCH TO SKELETAL WHEN CREATED)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Data")
	UStaticMeshComponent* WeaponTempMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Data")
	USkeletalMeshComponent* WeaponMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
	UBaseWeaponDataAsset* WeaponData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	EWeaponType CurWeaponType;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurDamage;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	float CurAttackRate;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	UStaticMeshComponent* CurWeaponTempMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	USkeletalMeshComponent* CurWeaponMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName CurWeaponSocket;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	AActor* CurWeaponOwner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int WeaponLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int CurWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int ExpForNextLevel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon Base")
	FCurveTableRowHandle CurLevelUpCurve;
	
protected:
	
	virtual void BeginPlay() override;
	
public:

	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void OnExpGained(int ExpGained);
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual bool HasLeveled();
	
	virtual void SetExpForCurrentLevel();
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual void SetUpData();
};
