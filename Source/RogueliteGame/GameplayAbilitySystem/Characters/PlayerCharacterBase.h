#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Comps/InteractionCompoment.h"
#include "Comps/LevelUpHandler.h"
#include "Components/CapsuleComponent.h"
#include "Comps/UILink.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/CharacterBaseAttribute.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"

#include "PlayerCharacterBase.generated.h"


class FCharacterBaseAttribute;
struct FInputActionValue;
class UInputMappingContext;
class UInputAction;
class UInputDataConfig;
class UUILink;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateAmmoDelegate,int,NewCurAmmo,int,NewReserveAmmo);

UCLASS()
class ROGUELITEGAME_API APlayerCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	APlayerCharacterBase();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	virtual void Tick(float DeltaTime) override;
	
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateAmmoDelegate UpdateAmmo;
	
	//This is temp
	FVector LastValidPos; 
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enchanced Input System")
	UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enchanced Input System")
	UInputDataConfig* InputActions;
	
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
	APlayerController* PlayerController;
	
	UFUNCTION(BlueprintCallable, Category = "Cursor")
	FVector ReturnCursorPosition();

protected:
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void PostInitializeComponents() override;
	
	UFUNCTION()
	void AlertCheckForClosest();
	
	UFUNCTION()
	void Attack(const FInputActionValue& Value);
	
	UFUNCTION()
	void Equip(const FInputActionValue& Value);
	
	UFUNCTION()
	void Reload();
	
	UFUNCTION()
	void Interact();

	UFUNCTION()
	void Move(const FInputActionValue& InputActionValue);
	
	void Dash();


	
/** TODO: Remove these functions and properties */
public:	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UAbilitySystemComponent* AbilitySystemComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AbilitySystem")
	TArray<TSubclassOf<UGameplayAbility>> StartingAbilities;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UCharacterBaseAttribute* BaseAttributeSet;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	TArray<FGameplayAbilitySpecHandle> GrantAbilites(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant);

	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void RemoveAbilites(TArray<FGameplayAbilitySpecHandle> AbilitiesToRemove);
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void SendAbilitesChangedEvent ();
};
