// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RogueliteGame/Weapons/Data/MeleeWeaponDataAsset.h"
#include "RogueliteGame/Weapons/Data/RangedWeaponDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "RogueliteGame/Game/ObjectPoolManager.h"
#include "WeaponManager.generated.h"


class AObjectPoolManager;
class APlayerCharacterBase;

UCLASS(BlueprintType, Blueprintable)
class ROGUELITEGAME_API UWeaponManager : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWeaponManager();
	
	//This is temp, remove this when the DataBase is created
	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	TSubclassOf<ABaseWeaponComp> PistolClass;
	
	
	UPROPERTY(BlueprintReadOnly,VisibleAnywhere)
	AObjectPoolManager* BulletPool;
		
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<ABaseWeaponComp*> CurrentEquippedWeapons;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	URangedWeaponDataAsset* CurRangedWeaponData;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	UMeleeWeaponDataAsset* CurMeleeWeaponData;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	APlayerCharacterBase* CurOwner;
	
	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly)
	TSubclassOf<AActor> ObjectPoolManager = AObjectPoolManager :: StaticClass();

	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ABaseWeaponComp* CurWeapon;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	ABaseWeaponComp* TempWeapon;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TMap<ABaseWeaponComp*, UStaticMesh*> WeaponMeshMap;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<FGameplayAbilitySpecHandle>  CurGrantedAbilities;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	FRotator LookAtDir; 
	
	//If weapons are skeletal meshes, switch this 
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	UStaticMeshComponent* CurWeaponMesh; 
	
	virtual void BeginPlay() override;

protected:
	// Called when the game starts

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void EquipSelectedWeapon(ABaseWeaponComp* SelectedWeapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void EquipWeapon(int SelectedWeapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void AddWeapon(TSubclassOf<ABaseWeaponComp> WeaponToAdd);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void SetCurWeaponData(ABaseWeaponComp* Weapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void UnequipWeapon();
	
	void Delay();
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void CheckWeaponType(ABaseWeaponComp* SelectedWeapon);
	
};
