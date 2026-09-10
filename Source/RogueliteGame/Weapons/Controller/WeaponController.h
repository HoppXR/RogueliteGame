// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "WeaponController.generated.h"


UCLASS(BlueprintType, Blueprintable)
class ROGUELITEGAME_API UWeaponController : public UActorComponent
{
	GENERATED_BODY()

public:
	UWeaponController();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	APlayerCharacterBase* OwnerPlayer;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	USkeletalMeshComponent* OSkeletalMesh;

	
	virtual void BeginPlay() override;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable)
	virtual void SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh);

	UFUNCTION(BlueprintCallable)
	virtual void TriggerComponent () PURE_VIRTUAL(TriggerController,);
};
