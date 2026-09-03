// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacterBase.h"

#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Input/InputDataConfig.h"
#include "RogueliteGame/Interfaces/RangedWeapon.h"

// Sets default values
APlayerCharacterBase::APlayerCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AbilitySystemComponent =  CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	WeaponsManager = CreateDefaultSubobject<UWeaponManager>(TEXT("WeaponsManager"));
	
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

// Called when the game starts or when spawned
void APlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	if (UCustomGameInstance* GameInstance = Cast<UCustomGameInstance>(GetGameInstance()) )
	{
		GameInstance-> MainPlayer = this;
	}
	
	
}


// Called every frame
void APlayerCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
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
	for (auto Ability  : AbilitiesToGrant)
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
	{
		return;
	}
	for (auto AbilityHandle : AbilitiesToRemove)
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

	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController -> GetLocalPlayer());
	Subsystem->ClearAllMappings();
	Subsystem -> AddMappingContext(InputMappingContext, 1);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (!InputActions) return;
	
	//
	//EnhancedInputComponent -> BindAction(InputActions -> Attack, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Attack);
	EnhancedInputComponent -> BindAction(InputActions -> EquipWeapon, ETriggerEvent::Triggered, this , &APlayerCharacterBase::Equip);
	
	
	PlayerController -> bShowMouseCursor == true;
}






void APlayerCharacterBase::Attack(const FInputActionValue& Value)
{
	if (const auto CurWeapon = WeaponsManager -> CurWeapon )
	{
		//change to ? : type if statment after false AKA Melee is implented 
		if (CurWeapon -> IsRanged)
		{
			if (CurWeapon -> Implements<URangedWeapon>())
			{
				IRangedWeapon::Execute_Fire(CurWeapon);
			}
		}
		else
		{
			//Note these for future Debugging
			UE_LOG(LogTemp,Warning, TEXT("This is a melee Weapoan"));
			GEngine -> AddOnScreenDebugMessage(-1, 0.5f,FColor::Cyan,"This is a melee Weapon");
		}
	}
}



void APlayerCharacterBase::Equip(const FInputActionValue& Value)
{
	float SlotToEquip = Value.Get<float>() - 1 ;

	GEngine -> AddOnScreenDebugMessage(-1, 0.5f,FColor::Cyan,FString::Printf(TEXT("Slot: %f"), SlotToEquip));

	FGameplayEventData EventData;
	EventData.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Equip"));
	EventData.EventMagnitude = SlotToEquip;
	
	GetAbilitySystemComponent() -> HandleGameplayEvent(EventData.EventTag, &EventData);
	
}



