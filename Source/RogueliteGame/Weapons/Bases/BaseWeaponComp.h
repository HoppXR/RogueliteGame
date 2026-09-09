// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeaponComp.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnExpGained, int, ExpGained);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelGained);

UENUM(BlueprintType) 
enum class EWeaponType : uint8
{
	Primary,
	Secondary,
	Melee,
};
UCLASS(meta = (PrioritizeCategories = "WeaponBase"))
class ROGUELITEGAME_API ABaseWeaponComp : public AActor
{
	
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseWeaponComp();
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnExpGained FOnExpGained;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FOnLevelGained FOnLevelGained;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	UStaticMeshComponent* WeaponTempMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	USkeletalMeshComponent* WeaponMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
	EWeaponType WeaponType;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	bool IsRanged; 
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon Base")
	FName WeaponSocket;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	AActor* WeaponOwner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int WeaponLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int CurWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int ExpForNextLevel;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon Base")
	FCurveTableRowHandle LevelUpCurve;
	
protected:
	UFUNCTION()
	void OnExpGained(int ExpGained);
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual bool HasLeveled();
	
	virtual void SetExpForCurrentLevel();
};
