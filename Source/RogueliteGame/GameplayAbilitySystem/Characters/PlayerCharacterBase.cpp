#include "PlayerCharacterBase.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayTagCountChanged.h"
#include "Components/AudioComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Interfaces/RangedWeaponInterface.h"
#include "Comps/InteractionCompoment.h"
#include "RogueliteGame/Game/ObjectPool/ObjectPoolManager.h"
#include "RogueliteGame/HealthSystem/HealthSystemComponent.h"
#include "RogueliteGame/Interactables/Base/InteractableBase.h"
#include "RogueliteGame/Interfaces/MeleeWeaponInterface.h" 
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "RogueliteGame/Input/InputDataConfig.h"


APlayerCharacterBase::APlayerCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	GetCapsuleComponent()->InitCapsuleSize(35.0f, 90.0f);
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	
	/** TODO: Remove */
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	UpgradeComponent = CreateDefaultSubobject<UUpgradeComponent>(TEXT("UpgradeComponent"));
	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	HealthSystemComponent = CreateDefaultSubobject<UHealthSystemComponent>("HealthSystemComponent");
	AudioComponent->SetupAttachment(RootComponent);

}

void APlayerCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (UCustomGameInstance* GameInstance = UCustomGameInstance::GetCustomGameInstance())
	{
		GameInstance->SetMainPlayer(this);
	}
}

void APlayerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Blueprint implementation
	WeaponsManager = GetComponentByClass<UWeaponManager>();
	InteractionComponent = GetComponentByClass<UInteractionCompoment>();
	LevelUpHandler = GetComponentByClass<ULevelUpHandler>();
	UILink = GetComponentByClass<UUILink>();
	AudioComponent->Sound = WalkingSound;
	
	ObjectPoolManagerRef = Cast<AObjectPoolManager>(GetWorld()->SpawnActor<AObjectPoolManager>(ObjectPoolManagerClass));  
	GetAbilitySystemComponent()->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag(FName("CD.Reload")), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &APlayerCharacterBase::UpdateReloadingCursor);
	GetWorld()->GetTimerManager().SetTimerForNextTick(this,&APlayerCharacterBase::Delay);
	/*if (WeaponsManager)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "WeaponsManager");
	}
	if (InteractionComponent)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "InteractionComponent");
	}
	if (LevelUpHandler)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "LevelUpHandler");
		}*/
	}

void APlayerCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (ReturnCurWeapon())
	{
		FVector CharacterPos = GetActorLocation();
		CharacterPos.Z = 0;
		FVector CursorPos = ReturnCursorPosition();
		WeaponsManager->LookAtDir = UKismetMathLibrary::FindLookAtRotation(CharacterPos,CursorPos);
		
	  SetActorRotation(WeaponsManager->LookAtDir);
	
	}
}

void APlayerCharacterBase::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

//	GEngine->AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Overlapping");

	if (OtherActor->Implements<UInteractableInterface>() )
	{	
		AInteractableBase* Interactable = Cast<AInteractableBase>(OtherActor);
		if (Interactable->CurInteractType != EInteractType::Collide)
		{
			InteractionComponent->AddInteractable(Interactable);
			if (InteractionComponent->HasMultipleInteractables() && !GetWorldTimerManager().IsTimerActive(ClosestCheckTimer))
			{
				const float DeltaTime = GetWorld()->GetDeltaSeconds();
				GetWorldTimerManager().SetTimer(
					ClosestCheckTimer, 
					this ,
					&APlayerCharacterBase::AlertCheckForClosest, 
					DeltaTime, 
					true );
			}
			else
			{
				AlertCheckForClosest();
			}
		}
		else
		{
			Interactable->Interact_Implementation(this);
		}
		
		
		
	}
}

void APlayerCharacterBase::NotifyActorEndOverlap(AActor* OtherActor)
{
	Super::NotifyActorEndOverlap(OtherActor);
	
//	GEngine->AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Stopped Overlapping");
	
	if (AInteractableBase* Interactable = Cast<AInteractableBase>(OtherActor))
	{
		InteractionComponent->RemoveInteractable(Interactable);
		
		if (!InteractionComponent->HasInteractables())
		{
			GetWorldTimerManager().ClearTimer(ClosestCheckTimer);
			InteractionComponent->ClearClosestInteractable();
		}
	}
}

void APlayerCharacterBase::AlertCheckForClosest()
{
	if (!InteractionComponent->HasMultipleInteractables()) GetWorldTimerManager().ClearTimer(ClosestCheckTimer);
	InteractionComponent->CheckForClosestInteractableDelegate.Broadcast();
//	GEngine->AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"Checking for closest");
}

void APlayerCharacterBase::Delay()
{
	UILink->UpdateHealthBar(HealthSystemComponent->GetCurrentHealth(), HealthSystemComponent->GetMaxHealth());
}


void APlayerCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
		GrantAbilites(StartingAbilities);
	}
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
	for (TSubclassOf Ability : AbilitiesToGrant)
	{
		auto SpecHandle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec(Ability, 1, -1, this));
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
	
	//UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, EventData.EventTag, EventData);
}

void APlayerCharacterBase::UpdateReloadingCursor(const FGameplayTag Tag, int32 TagCount)
{
	UTexture2D* LastCursor = nullptr;
	switch (TagCount)
	{
	//Removed 
	case 0:
		UpdateCursor.Broadcast(FLinearColor::White,false);
		
		UILink->BlockCursorChange(false);
		
		LastCursor = UILink->ReturnPreviousCrosshairSprite();
		GEngine->AddOnScreenDebugMessage(-1, 100.0f , FColor::Yellow,"Reload Complete");

		UILink->ChangeCrosshairSprite(LastCursor,false);
		
		break;
		
	//Added
	case 1:	
		UpdateCursor.Broadcast(FLinearColor::Gray,false);
		
		UILink->BlockCursorChange(true);
		
		UILink->ChangeCrosshairSprite(UILink->GetCrosshairSprite("Reload"),false);
		GEngine->AddOnScreenDebugMessage(-1, 100.0f , FColor::Yellow,"InReloading");

		break;
	default: ;
		GEngine->AddOnScreenDebugMessage(-1, 100.0f , FColor::Yellow,"PAIN");
	}
}

void APlayerCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerController = Cast<APlayerController>(GetController());
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer());
	Subsystem->ClearAllMappings();
	Subsystem->AddMappingContext(InputMappingContext, 1);
	
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (!InputDataAsset) return;
	
	EnhancedInputComponent->BindAction(InputDataAsset->Attack, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Attack);
	EnhancedInputComponent->BindAction(InputDataAsset->EquipWeapon, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Equip);
	EnhancedInputComponent->BindAction(InputDataAsset->Reload, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Reload);
	EnhancedInputComponent->BindAction(InputDataAsset->Interact, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Interact);
	EnhancedInputComponent->BindAction(InputDataAsset->Move, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Move);
	EnhancedInputComponent->BindAction(InputDataAsset->Move, ETriggerEvent::Completed, this, &APlayerCharacterBase::StopMove);
	EnhancedInputComponent->BindAction(InputDataAsset->Dash, ETriggerEvent::Started, this, &APlayerCharacterBase::Dash);
	EnhancedInputComponent->BindAction(InputDataAsset->Pause, ETriggerEvent::Triggered, this, &APlayerCharacterBase::Pause);
	EnhancedInputComponent->BindAction(InputDataAsset->DisplayStats, ETriggerEvent::Triggered, this, &APlayerCharacterBase::DisplayStats);

	PlayerController->SetShowMouseCursor(true);
	PlayerController-> bEnableMouseOverEvents = true;
	PlayerController-> bEnableClickEvents = true;
}

ABaseWeaponComp* APlayerCharacterBase::ReturnCurWeapon()
{
	return WeaponsManager->CurWeapon;
}

FVector APlayerCharacterBase::ReturnCursorPosition()
{
	FHitResult Result;
	bool HasHit = PlayerController->GetHitResultUnderCursorByChannel(UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1), true ,Result);
	if (HasHit)
	{
		FVector CursorPos = FVector(Result.Location.X, Result.Location.Y,0);
		//GEngine->AddOnScreenDebugMessage(-1, 1.0f ,FColor::Cyan, FString::Printf(TEXT("X: %f  Y: %f"), CursorPos.X, CursorPos.Y));
		LastValidPos = CursorPos;
		return CursorPos;
	}
	// GEngine->AddOnScreenDebugMessage(-1, 1,FColor::Cyan,"No Hits");
	return LastValidPos;
}




void APlayerCharacterBase::Equip(const FInputActionValue& Value)
{
	WeaponsManager->EquipWeaponFromInv(Value.Get<float>() - 1);
	UpdateModifiers.Broadcast(ReturnCurWeapon()->WeaponUpgradeData, ReturnCurWeapon());
	
	FGameplayTagContainer tagsToCancel;
	tagsToCancel.AddTag(FGameplayTag::RequestGameplayTag(FName("CD.Reload")));
	GetAbilitySystemComponent()->RemoveActiveEffectsWithGrantedTags(tagsToCancel);
	UILink->UpdateAllDisplays(ReturnCurWeapon());
}

void APlayerCharacterBase::CancelAllAbilites()
{
	GetAbilitySystemComponent()->CancelAllAbilities();
}



void APlayerCharacterBase::Attack(const FInputActionValue& Value)
{
	if (ABaseWeaponComp* CurWeapon = ReturnCurWeapon())
	{
		if (CurWeapon->Implements<URangedWeaponInterface>())
		{
			IRangedWeaponInterface::Execute_Fire(CurWeapon);
		}
		if (CurWeapon->Implements<UMeleeWeaponInterface>())
		{
			IMeleeWeaponInterface::Execute_Slash(CurWeapon);
		}
	}
}

void APlayerCharacterBase::Reload()
{
	if (ABaseWeaponComp* CurWeapon = ReturnCurWeapon())
	{
		if (CurWeapon->Implements<URangedWeaponInterface>())
		{
			
			IRangedWeaponInterface::Execute_Reload(CurWeapon);
		}
	}
}

void APlayerCharacterBase::Interact()
{
	if (AInteractableBase* Closest = InteractionComponent->ClosestInteractable)
	{
		Closest->Interact_Implementation(this);
		InteractionComponent->CheckForClosestInteractableDelegate.Broadcast();
	}
}

void APlayerCharacterBase::Move(const FInputActionValue& Value)
{
	const FVector2D MovementValue = Value.Get<FVector2D>();

	if (Controller)
	{
		// gets the camera orientation
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// sets movement direction based on camera rotation
		const FVector DirectionX = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		const FVector DirectionY = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// applies the result
		AddMovementInput(DirectionX, MovementValue.X);
		AddMovementInput(DirectionY, MovementValue.Y);
		if (bIsPaused || MovementValue == FVector2D::ZeroVector || GetAbilitySystemComponent()-> HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("CD.Dash"))))
		{
			AudioComponent->Stop();
			return;
		}
		AudioComponent->VolumeMultiplier = 2; 
		if (!AudioComponent->IsPlaying()) AudioComponent->Play();
	}
}


void APlayerCharacterBase::StopMove(const FInputActionValue& Value)
{
	AudioComponent->Stop();
}

void APlayerCharacterBase::Dash()
{
	FGameplayEventData EventData;
	EventData.EventTag = FGameplayTag::RequestGameplayTag(FName("GameAbility.Player.Dash"));
	AbilitySystemComponent->HandleGameplayEvent(EventData.EventTag, &EventData);
}

void APlayerCharacterBase::Pause()
{
	bIsPaused = !bIsPaused;
	
	if (bIsPaused)
	{
		FInputModeUIOnly InputModeUIOnly;
		InputModeUIOnly.SetLockMouseToViewportBehavior(EMouseLockMode::LockAlways);
		PlayerController->FlushPressedKeys();
		PlayerController->SetInputMode(InputModeUIOnly);
	}
	UILink-> ChangeCrosshairSprite(bIsPaused ? UILink->GetCrosshairSprite("Default") : ReturnCurWeapon()->WeaponData->WeaponCursor,!bIsPaused);
	GetWorldSettings()->SetTimeDilation(bIsPaused ?  0 : 1);
	SetActorTickEnabled(!bIsPaused);
	UILink-> ShowPauseMenu(bIsPaused);
}

void APlayerCharacterBase::DisplayStats()
{
	bStatsShown = !bStatsShown;
	UILink->ShowStatsDisplay(bStatsShown);
}
