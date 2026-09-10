// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponManager.h"

#include <numbers>

#include "GameFramework/CharacterMovementComponent.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RogueliteGame/Weapons/Completed/Pistol.h"
#include "Kismet/GameplayStatics.h"
#include "RogueliteGame/Game/ObjectPoolManager.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"


// Sets default values for this component's properties
UWeaponManager::UWeaponManager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}


// Called when the game starts
void UWeaponManager::BeginPlay()
{
	Super::BeginPlay();
	GetWorld() -> GetTimerManager().SetTimerForNextTick(this,&UWeaponManager::Delay);
	//Remove with a DataBase search when created
	
}


// Called every frame
void UWeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UWeaponManager::EquipSelectedWeapon(ABaseWeaponComp* SelectedWeapon)
{
	if (SelectedWeapon == CurWeapon)
	{
		UnequipWeapon();
		if (UCharacterMovementComponent* MovementComponent = CurOwner -> GetCharacterMovement())
		{
			MovementComponent -> bOrientRotationToMovement = true;
		}
	}
	else
	{
		UnequipWeapon();
		SetCurWeaponData(SelectedWeapon);
		if (UCharacterMovementComponent* MovementComponent = CurOwner -> GetCharacterMovement())
		{
			MovementComponent -> bOrientRotationToMovement = false;
		}
	}
}

void UWeaponManager::EquipWeapon(int SelectedWeapon)
{
	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,FString::Printf(TEXT("Weapons Equipped: %d"), CurrentEquippedWeapons.Num()));
	
	
	ABaseWeaponComp* Weapon = CurrentEquippedWeapons[SelectedWeapon];
	GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,Weapon -> GetDebugName(Weapon));

	Weapon ? EquipSelectedWeapon(Weapon) : UnequipWeapon();
}

void UWeaponManager::AddWeapon(TSubclassOf<ABaseWeaponComp> WeaponToAdd)
{
	if (!WeaponToAdd)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invaild Weapon to add"));
	
	}
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = CurOwner;
	
	TempWeapon = GetWorld() ->SpawnActor<ABaseWeaponComp>(WeaponToAdd,FVector::ZeroVector,FRotator::ZeroRotator, SpawnParams );
	
	if (TempWeapon)
	{
		CheckWeaponType(TempWeapon);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invaild Temp Weapon"));
	}
	
	TempWeapon ->WeaponTempMesh -> SetVisibility(false, true);
	
	FAttachmentTransformRules Rules (EAttachmentRule ::SnapToTarget , EAttachmentRule ::SnapToTarget , EAttachmentRule::SnapToTarget , true);
	TempWeapon -> AttachToComponent(CurOwner->GetMesh(),Rules,TempWeapon ->WeaponSocket );
	
	CurrentEquippedWeapons.AddUnique(TempWeapon);
}
void UWeaponManager::SetCurWeaponData(ABaseWeaponComp* Weapon)
{
	CurWeapon = Weapon;
	CurWeaponMesh = CurWeapon -> WeaponTempMesh;
	if (CurWeapon)
	{
		
		CurOwner -> LevelUpHandler ->LinkCurWeapon.Broadcast(CurWeapon);
		
		CheckWeaponType(CurWeapon);
	}
	else
	{
		GEngine -> AddOnScreenDebugMessage(-1, 1.0f,FColor::Cyan,"CurWeaponMesh inval");
	}

	
	//Missing LinkCur Weapon and BPACLevelUPHandler 

}

void UWeaponManager::UnequipWeapon()
{
	if (CurWeaponMesh)
	{
		CurWeaponMesh -> SetVisibility(false, true);
		CurWeapon = nullptr;
		CurWeaponMesh = nullptr;
		CurOwner -> RemoveAbilites(CurGrantedAbilities);
	}
}

void UWeaponManager::Delay()
{
	
	if (UCustomGameInstance* CustomGameInstance = UCustomGameInstance::GetCustomGameInstance())
	{
		CurOwner = CustomGameInstance -> MainPlayer;
		AddWeapon(PistolClass);
		if (auto FoundObjectPoolManager = Cast <AObjectPoolManager>(UGameplayStatics::GetActorOfClass(this,ObjectPoolManager )))
		{
			BulletPool = FoundObjectPoolManager;
		}
	}
}

void UWeaponManager::	CheckWeaponType(ABaseWeaponComp* SelectedWeapon)
{
	if (SelectedWeapon)
	{
		if (SelectedWeapon -> IsRanged)
		{
			CurRangedWeaponData = Cast<ARangedWeaponComp>(SelectedWeapon) -> WeaponData;
			
		
			if (CurWeapon)
			{
				CurWeaponMesh->SetVisibility(true, true);
				CurGrantedAbilities = CurOwner -> GrantAbilites(CurRangedWeaponData ->AbilitiesToGrant);
			}
			//Check if this triggers the inner functions (Grant Abilities )
		}
	}
  
}


