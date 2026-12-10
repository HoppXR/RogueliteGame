#pragma once
#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "InputActionValue.h"

#include "Comps/LevelUpHandler.h"
#include "Comps/UILink.h"
#include "RogueliteGame/Weapons/Controller/WeaponManager.h"
#include "Comps/UpgradeComponent.h"
#include "GameFramework/Character.h"
#include "PlayerCharacterBase.generated.h"

class UAbilityAsync_WaitGameplayTagCountChanged;
class UInputDataConfig;
class UInputMappingContext;
class UHealthSystemComponent;
class UInteractionCompoment;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FUpdateAmmoDelegate, bool,  int , int );

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateModifers,FWeaponUpgradeDataValues, NewWeaponUpgradeDataValues, ABaseWeaponComp*, CurWeapon);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateCursor, FLinearColor, NewColor, bool , bShouldBeStored);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdateHoverObjCount,bool , b_IsRemoving);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdateReloadUI,float , UIPercentage );

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FUpdateStatsDisplay,EPassiveUpgradeType, UpgradeType,ABaseWeaponComp*, CurWeapon );

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FUpdatePauseState,bool , bIsPaused );

class UUILink;


UCLASS()
class ROGUELITEGAME_API APlayerCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	APlayerCharacterBase();

	UFUNCTION()
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void PostInitializeComponents() override;

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	virtual void Tick(float DeltaTime) override;
	
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;
	
	UFUNCTION(BlueprintCallable)
	void CancelAllAbilites();
	
	FUpdateAmmoDelegate UpdateAmmo;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdatePauseState UpdatePauseState;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateModifers UpdateModifiers;

	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateStatsDisplay UpdateStatsDisplay;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateCursor UpdateCursor;
	
	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateHoverObjCount UpdateHoverObjCount;

	UPROPERTY(BlueprintAssignable, Category = "Events", BlueprintCallable)
	FUpdateReloadUI UpdateReloadUI;
	
	UPROPERTY()
	UAbilityAsync_WaitGameplayTagCountChanged* WaitReloadChanged;
	//This is temp
	FVector LastValidPos; 
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	UWeaponManager* WeaponsManager;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level Up")
	ULevelUpHandler* LevelUpHandler;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UUILink* UILink;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UUpgradeComponent* UpgradeComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	UInteractionCompoment* InteractionComponent;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	UHealthSystemComponent* HealthSystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Interaction")
	FTimerHandle ClosestCheckTimer;
	
	UPROPERTY( BlueprintReadOnly, Category = "Sound")
	TObjectPtr<UAudioComponent> AudioComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sound")
	USoundWave* WalkingSound;
	
protected:
	
	UPROPERTY()
	APlayerController* PlayerController;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input System")
	UInputMappingContext* InputMappingContext;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enhanced Input System")
	UInputDataConfig* InputDataAsset;
	
	UPROPERTY()
	bool bIsPaused = false;
	
	UPROPERTY()
	bool bStatsShown = false;
	
public:
	
	UFUNCTION(BlueprintCallable)
	ABaseWeaponComp* ReturnCurWeapon();
	
	UFUNCTION(BlueprintCallable, Category = "Cursor")
	FVector ReturnCursorPosition();
	
	UFUNCTION()
	void UpdateReloadingCursor(const FGameplayTag Tag,int32 TagCount);
	
	UFUNCTION()
	void Reload();
protected:
	UFUNCTION()
	void AlertCheckForClosest();

	UFUNCTION()
	void UpdatePause(bool bIsPausedState);
	
	UFUNCTION()
	void Delay();

	UFUNCTION()
	void Attack(const FInputActionValue& Value);
	
	UFUNCTION()
	void Equip(const FInputActionValue& Value);
	
	UFUNCTION()
	void Interact();

	UFUNCTION()
	void Move(const FInputActionValue& InputActionValue);
	
	UFUNCTION()
	void StopMove(const FInputActionValue& Value);

	UFUNCTION()
	void Dash();
	
	UFUNCTION()
	void Pause();

	UFUNCTION()
	void DisplayStats();
	
public:	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	EWeaponType EquippedWeaponType;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<AObjectPoolManager> ObjectPoolManagerClass;
	
	UPROPERTY(BlueprintReadOnly)
	AObjectPoolManager* ObjectPoolManagerRef;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UAbilitySystemComponent* AbilitySystemComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AbilitySystem")
	TArray<TSubclassOf<UGameplayAbility>> StartingAbilities;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	TArray<FGameplayAbilitySpecHandle> GrantAbilites(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant);

	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void RemoveAbilites(TArray<FGameplayAbilitySpecHandle> AbilitiesToRemove);
	
	UFUNCTION(BlueprintCallable, Category = "AbilitySystem")
	void SendAbilitesChangedEvent();
};