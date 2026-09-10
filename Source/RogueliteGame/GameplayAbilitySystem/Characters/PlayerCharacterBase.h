// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/WeaponAttributeSet.h"
#include "EnhancedInputComponent.h"
#include "Comps/InteractionCompoment.h"
#include "Comps/LevelUpHandler.h"
#include "Components/CapsuleComponent.h"
#include "Comps/UILink.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/CharacterBaseAttribute.h"
#include "RogueliteGame/Interfaces/Interact.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"
#include "RogueliteGame/UI/LevelUpUI.h"


#include "PlayerCharacterBase.generated.h"
class FCharacterBaseAttribute;
struct FInputActionValue;
class UInputMappingContext;
class UInputAction;
class UInputDataConfig;
UCLASS()
class ROGUELITEGAME_API APlayerCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacterBase();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enchanced Input System")
	UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enchanced Input System")
	UInputDataConfig* InputActions;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UCharacterBaseAttribute* BaseAttributeSet;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UWeaponAttributeSet* WeaponsModsAttributeSet;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	UWeaponManager* WeaponsManager;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Up")
	ULevelUpHandler* LevelUpHandler;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UUILink* UILink;
	
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	UInteractionCompoment* InteractionComponent;
	
	FTimerHandle ClosestCheckTimer;
	
	UPROPERTY()
	APlayerController* PlayerController ;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AbilitySystem")
	EGameplayEffectReplicationMode AscReplicationMode = EGameplayEffectReplicationMode::Mixed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AbilitySystem")
	TArray<TSubclassOf<UGameplayAbility>> StartingAbilities;
	


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;

	virtual void OnRep_PlayerState() override;

	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	TArray<FGameplayAbilitySpecHandle> GrantAbilites(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant);

	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void RemoveAbilites(TArray<FGameplayAbilitySpecHandle> AbilitiesToRemove);
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void SendAbilitesChangedEvent ();
	

	UFUNCTION(BlueprintCallable, Category = "Cursor")
	FVector ReturnCursorPosition();

	
	void AlertCheckForClosest();
	void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	void NotifyActorEndOverlap(AActor* OtherActor) override;
	
	void PostInitializeComponents() override;
	
	
	
	void Attack(const FInputActionValue& Value);
	void Equip(const FInputActionValue& Value);
	void Reload(const FInputActionValue& InputActionValue);
	void Interact(const FInputActionValue& InputActionValue);
};
