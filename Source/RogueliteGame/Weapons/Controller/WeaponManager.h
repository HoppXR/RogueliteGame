// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/Weapons/Bases/BaseWeaponComp.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RogueliteGame/Weapons/Data/Base/MeleeWeaponDataAsset.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "RogueliteGame/Game/ObjectPoolManager.h"
#include "WeaponManager.generated.h"


struct FGameplayAbilitySpecHandle;
class AObjectPoolManager;
class APlayerCharacterBase;

UCLASS(BlueprintType, Blueprintable)
class ROGUELITEGAME_API UWeaponManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UWeaponManager();
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapons")
	TSubclassOf<ABaseWeaponComp> PistolClass;
	
	UPROPERTY(BlueprintReadOnly,VisibleAnywhere)
	AObjectPoolManager* BulletPool;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ABaseWeaponComp* PrimarySlot ;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ABaseWeaponComp* SecondarySlot ;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ABaseWeaponComp* MeleeSlot; 
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	URangedWeaponDataAsset* CurRangedWeaponData;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	UMeleeWeaponDataAsset* CurMeleeWeaponData;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	APlayerCharacterBase* CurOwner;
	
	UPROPERTY(BlueprintReadOnly, BlueprintReadOnly)
	TSubclassOf<AActor> ObjectPoolManager = AObjectPoolManager :: StaticClass();
	
	UPROPERTY()
	FTimerHandle DelayTimerHandle;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	ABaseWeaponComp* CurWeapon;
	
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TMap<ABaseWeaponComp*, UStaticMesh*> WeaponMeshMap;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<FGameplayAbilitySpecHandle>  CurGrantedAbilities;
	
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	FRotator LookAtDir; 
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	UStaticMeshComponent* CurWeaponMesh; 
	
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void EquipSelectedWeapon(ABaseWeaponComp* SelectedWeapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void EquipWeaponFromInv(int SelectedWeapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void AddWeapon(TSubclassOf<ABaseWeaponComp> WeaponToAdd);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void SetCurWeaponData(ABaseWeaponComp* Weapon);
	
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void UnequipWeapon();
	
	UFUNCTION()
	void Delay();
	
	UFUNCTION()
	void CheckSlotForWeapon(ABaseWeaponComp* SlotToCheck);
	
	//Note that the optional bool output dictates if the current weapon is ranged 
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	bool CheckWeaponType(ABaseWeaponComp* SelectedWeapon);
	
};
