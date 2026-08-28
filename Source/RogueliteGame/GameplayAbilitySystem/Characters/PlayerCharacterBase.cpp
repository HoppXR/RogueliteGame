// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerCharacterBase.h"

#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/CharacterBaseAttribute.h"
#include "RogueliteGame/GameplayAbilitySystem/AttributeSet/WeaponAttributeSet.h"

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

// Called when the game starts or when spawned
void APlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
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
// Called to bind functionality to input
void APlayerCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


