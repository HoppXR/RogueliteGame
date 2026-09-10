// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RogueliteGame/Interfaces/Interact.h"
#include "InteractableBase.generated.h"

UCLASS()
class ROGUELITEGAME_API AInteractableBase : public AActor , public IInteract
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AInteractableBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void Interact_Implementation(AActor* Initializer) override;
};
