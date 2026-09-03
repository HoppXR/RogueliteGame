// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WeaponController.h"
#include "WeaponFireController.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ROGUELITEGAME_API UWeaponFireController : public UWeaponController
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWeaponFireController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayEventData Payload;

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
