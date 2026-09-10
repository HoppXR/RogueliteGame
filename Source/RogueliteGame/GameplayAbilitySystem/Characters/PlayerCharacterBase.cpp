// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacterBase.h"
#include <tuple>

#include "Comps/UILink.h"
#include "Kismet/KismetMathLibrary.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Input/InputDataConfig.h"
#include "RogueliteGame/Interfaces/RangedWeapon.h"

// Sets default values
APlayerCharacterBase::APlayerCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AbilitySystemComponent =  CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	
	GetCapsuleComponent() -> InitCapsuleSize(35.0f, 90.0f);
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement() -> bOrientRotationToMovement = true;
	GetCharacterMovement() -> RotationRate = FRotator(0.0f, 50.0f, 0.0f);
	
	GetCharacterMovement() -> JumpZVelocity = 500.f;
	GetCharacterMovement() -> AirControl = 0.35f;
	GetCharacterMovement() -> MaxWalkSpeed = 500.0f;
	GetCharacterMovement() -> MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement() -> BrakingDecelerationWalking = 2000.0f;
	GetCharacterMovement() -> BrakingDecelerationFalling = 1500.0f;
	
	BaseAttributeSet = CreateDefaultSubobject<UCharacterBaseAttribute>(TEXT("BaseAttributeSet"));
	WeaponsModsAttributeSet = CreateDefaultSubobject<UWeaponAttributeSet>("WeaponsModsAttributeSet");
}

void APlayerCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (UCustomGameInstance* GameInstance = UCustomGameInstance::GetCustomGameInstance())
	{
		GameInstance -> SetMainPlayer(this);
	}
}

// Called when the game starts or when spawned
void APlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	// if (UCustomGameInstance* GameInstance = UCustomGameInstance::GetCustomGameInstance())
	// {
	// 	GameInstance -> SetMainPlayer(this);
	// }
	WeaponsManager = FindComponentByClass<UWeaponManager>();
	InteractionComponent = FindComponentByClass<UInteractionCompoment>();
	LevelUpHandler = FindComponentByClass<ULevelUpHandler>();
	UILink = FindComponentByClass<UUILink>();
	/*if (WeaponsManager)
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"WeaponsManager");
	}
	if (InteractionComponent)
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"InteractionComponent");
	}
	if (LevelUpHandler)
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"LevelUpHandler");
	}*/
}


// Called every frame
void APlayerCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (WeaponsManager->CurWeapon)
	{
	  auto WeaponPos = 	WeaponsManager -> CurWeapon -> GetActorLocation() ;
		WeaponPos.Z = 0; 
	  auto CursorPos = 	ReturnCursorPosition();
		WeaponsManager -> LookAtDir = UKismetMathLibrary :: FindLookAtRotation(WeaponPos, CursorPos);
		float POP = WeaponsManager -> LookAtDir.Pitch;
		GEngine -> AddOnScreenDebugMessage(-1,1.0f,FColor::Black , FString::Printf(TEXT("Look at X: %f" ), POP));
		GetMesh() -> SetRelativeRotation(WeaponsManager -> LookAtDir -  FRotator(0,90,0) ) ;
	}
}


void APlayerCharacterBase::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Overlapping");

	if (AInteractableBase* Interactable = Cast<AInteractableBase>(OtherActor))
	{
	    InteractionComponent -> AddInteractable(Interactable);
		
		if (InteractionComponent ->HasMultipleInteractables() && !GetWorldTimerManager().IsTimerActive(ClosestCheckTimer))
		{
			GetWorldTimerManager().SetTimer(ClosestCheckTimer, this , &APlayerCharacterBase::AlertCheckForClosest, 0.2f, true );
		}
		else
		{
			AlertCheckForClosest();
		}
	}
}

void APlayerCharacterBase::AlertCheckForClosest()
{
	InteractionComponent -> CheckForClosestInteractableDelegate.Broadcast();
	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Checking for closest");

}

void APlayerCharacterBase::NotifyActorEndOverlap(AActor* OtherActor)
{
	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Stopped Overlapping");
	Super::NotifyActorEndOverlap(OtherActor);
	if (AInteractableBase* Interactable = Cast<AInteractableBase>(OtherActor))
	{
		InteractionComponent -> RemoveInteractable(Interactable);
		if (!InteractionComponent -> HasInteractables())
		{
			GetWorldTimerManager().ClearTimer(ClosestCheckTimer);
		}
		
	}
}



void APlayerCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent -> InitAbilityActorInfo(this, this);
		GrantAbilites(StartingAbilities);
	}
}
void APlayerCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	if(AbilitySystemComponent) AbilitySystemComponent -> InitAbilityActorInfo(this, this);
}

// Abilities 

UAbilitySystemComponent* APlayerCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

TArray<FGameplayAbilitySpecHandle> APlayerCharacterBase::GrantAbilites(TArray<TSubclassOf<UGameplayAbility>> AbilitiesToGrant)
{
	if (!AbilitySystemComponent)
	{
		return TArray<FGameplayAbilitySpecHandle>();
	}

	TArray<FGameplayAbilitySpecHandle> AbilitiesHandles;
	for (TSubclassOf Ability  : AbilitiesToGrant)
	{
		auto SpecHandle =  AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(Ability, 1, -1, this));
		AbilitiesHandles.Add(SpecHandle);
	}
	SendAbilitesChangedEvent();
	return AbilitiesHandles;
}

void APlayerCharacterBase::RemoveAbilites(TArray<FGameplayAbilitySpecHandle> AbilitiesToRemove)
{
	if (!AbilitySystemComponent)
		return;
	
	for (FGameplayAbilitySpecHandle AbilityHandle : AbilitiesToRemove)
	{
		AbilitySystemComponent->ClearAbility(AbilityHandle);
	}
	SendAbilitesChangedEvent();
}

void APlayerCharacterBase::SendAbilitesChangedEvent()
{
	FGameplayEventData EventData;
	EventData.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Abilities.Changed"));
	EventData.Instigator = this;
	EventData.Target = this; 
	
	UAbilitySystemBlueprintLibrary :: SendGameplayEventToActor(this, EventData.EventTag, EventData);
}




// Enchanced Inputs
// Called to bind functionality to input
void APlayerCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerController = Cast<APlayerController>(GetController());
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController -> GetLocalPlayer());
	Subsystem->ClearAllMappings();
	Subsystem -> AddMappingContext(InputMappingContext, 1);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (!InputActions) return;
	
	
	EnhancedInputComponent -> BindAction(InputActions -> Attack, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Attack);
	EnhancedInputComponent -> BindAction(InputActions -> EquipWeapon, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Equip);
	EnhancedInputComponent ->BindAction(InputActions ->Reload, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Reload);
	EnhancedInputComponent ->BindAction(InputActions -> Interact, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Interact);
	PlayerController -> SetShowMouseCursor(true);
}

FVector APlayerCharacterBase::ReturnCursorPosition()
{
	FHitResult Result;
	bool HasHit = PlayerController -> GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_Visibility), true ,Result);
	if (HasHit)
	{
		FVector Debug = FVector(Result.Location.X, Result.Location.Y, 0);
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f ,FColor::Cyan, FString::Printf(TEXT("ProjSpeed: %f" ),Debug.X));
		return Debug ;
	}
	// GEngine -> AddOnScreenDebugMessage(-1, 1,FColor::Cyan,"No Hits");
	return FVector::ZeroVector;
}


void APlayerCharacterBase::Attack(const FInputActionValue& Value)
{
	if (ABaseWeaponComp* CurWeapon = WeaponsManager->CurWeapon)
	{
		if (CurWeapon->Implements<URangedWeapon>())
		{
			IRangedWeapon::Execute_Fire(CurWeapon);
		}
		else
		{
			//Note these for future Debugging

			GEngine->AddOnScreenDebugMessage(-1, 1, FColor::Cyan, "This is a melee Weapon");
		}
	}
}



void APlayerCharacterBase::Equip(const FInputActionValue& Value)
{

	GEngine -> AddOnScreenDebugMessage(-1, 0.5f,FColor::Cyan,FString::Printf(TEXT("Slot: %f"), Value.Get<float>() - 1));

	FGameplayEventData EventData;
	EventData.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Equip"));
	EventData.EventMagnitude = Value.Get<float>() - 1 ;
	
	GetAbilitySystemComponent() -> HandleGameplayEvent(EventData.EventTag, &EventData);
	
}

void APlayerCharacterBase::Reload(const FInputActionValue& InputActionValue)
{
	if (const auto CurWeapon = WeaponsManager -> CurWeapon )
	{
		//change to ? : type if statment after false AKA Melee is implented 
		if (CurWeapon -> IsRanged)
		{
			if (CurWeapon -> Implements<URangedWeapon>())
			{
				IRangedWeapon::Execute_Reload(CurWeapon);
			}
		}
		else
		{
		
			GEngine -> AddOnScreenDebugMessage(-1, 1,FColor::Cyan,"This is a melee Weapon");
		}
	}
}

void APlayerCharacterBase::Interact(const FInputActionValue& InputActionValue)
{
	if (AInteractableBase* Closest = InteractionComponent->ClosestInteractable)
	{
		Closest -> Interact_Implementation (this);
	}
}





