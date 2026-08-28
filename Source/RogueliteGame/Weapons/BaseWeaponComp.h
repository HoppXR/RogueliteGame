// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "BaseWeaponComp.generated.h"

UCLASS()
class ROGUELITEGAME_API ABaseWeaponComp : public AActor
{
	enum EWeaponType
	{
		Primary,
		Secondary,
		Melee,
	};
	GENERATED_BODY()

public:
	
	
	// Sets default values for this actor's properties
	ABaseWeaponComp();
	UStaticMesh* WeaponTempMesh;
	
	EWeaponType WeaponType;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	bool IsRanged; 
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FName WeaponSocket;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	APlayerCharacterBase* WeaponOwner;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int WeaponLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int CurWeaponExp;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	int ExpForNextLevel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon Base")
	FCurveTableRowHandle LevelUpCurve;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION(BlueprintCallable, Category = "Weapon Base")
	virtual void HasLevel(bool GainedLevel);
	
	
};
