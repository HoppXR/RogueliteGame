// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponController.h"
#include "WeaponReloadController.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ROGUELITEGAME_API UWeaponReloadController : public UWeaponController
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWeaponReloadController();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	virtual void SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh) override;
	virtual void TriggerComponent() override;
};
