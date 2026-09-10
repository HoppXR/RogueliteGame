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


UWeaponManager::UWeaponManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UWeaponManager::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UWeaponManager::Delay);
}


void UWeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UWeaponManager::EquipSelectedWeapon(ABaseWeaponComp* SelectedWeapon)
{
	if (SelectedWeapon == CurWeapon)
	{
		UnequipWeapon();
		//CurOwner->GetCharacterMovement()->bOrientRotationToMovement = true;
	}
	else
	{
		UnequipWeapon();
		SetCurWeaponData(SelectedWeapon);
		//CurOwner->GetCharacterMovement() ->bOrientRotationToMovement = false;
	}
}

void UWeaponManager::EquipWeapon(int SelectedWeapon)
{
	//	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan,FString::Printf(TEXT("Weapons Equipped: %d"), CurrentEquippedWeapons.Num()));
	//	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, Weapon->GetDebugName(Weapon));
	if (ABaseWeaponComp* Weapon = CurrentEquippedWeapons[SelectedWeapon])
	{
		EquipSelectedWeapon(Weapon);
	}
	else
	{
		UnequipWeapon();
	}
}

void UWeaponManager::AddWeapon(TSubclassOf<ABaseWeaponComp> WeaponToAdd)
{
	if (!WeaponToAdd)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invaild Weapon to add"));
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = CurOwner;

	TempWeapon = GetWorld()->SpawnActor<ABaseWeaponComp>(WeaponToAdd, FVector::ZeroVector, FRotator::ZeroRotator,
	                                                     SpawnParams);
	
	if (TempWeapon)
	{
		CheckWeaponType(TempWeapon);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invaild Temp Weapon"));
	}

	TempWeapon->WeaponTempMesh->SetVisibility(false, true);

	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
	                                EAttachmentRule::SnapToTarget, true);
	TempWeapon->AttachToComponent(CurOwner->GetMesh(), Rules, TempWeapon->WeaponSocket);

	CurrentEquippedWeapons.AddUnique(TempWeapon);
}

void UWeaponManager::SetCurWeaponData(ABaseWeaponComp* Weapon)
{
	CurWeapon = Weapon;
	CurWeaponMesh = CurWeapon->WeaponTempMesh;
	if (CurWeapon)
	{
		CurOwner->LevelUpHandler->LinkCurWeapon.Broadcast(CurWeapon);

		CheckWeaponType(CurWeapon);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "CurWeaponMesh inval");
	}
}

void UWeaponManager::UnequipWeapon()
{
	if (CurWeaponMesh)
	{
		CurWeaponMesh->SetVisibility(false, true);
		CurWeapon = nullptr;
		CurWeaponMesh = nullptr;
		CurOwner->RemoveAbilites(CurGrantedAbilities);
	}
}

void UWeaponManager::Delay()
{
	if (UCustomGameInstance* CustomGameInstance = UCustomGameInstance::GetCustomGameInstance())
	{
		CurOwner = CustomGameInstance->MainPlayer;
		AddWeapon(PistolClass);

		if (AObjectPoolManager* FoundObjectPoolManager = Cast<AObjectPoolManager>(
			UGameplayStatics::GetActorOfClass(this, ObjectPoolManager)))
		{
			BulletPool = FoundObjectPoolManager;
		}
	}
}

void UWeaponManager::CheckWeaponType(ABaseWeaponComp* SelectedWeapon)
{
	if (SelectedWeapon)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "SelectedWeapon inval");
		return;
	}
	if (SelectedWeapon->Implements<URangedWeapon>())
	{
		CurRangedWeaponData = Cast<ARangedWeaponComp>(SelectedWeapon)->WeaponData;

		if (CurWeapon)
		{
			CurWeaponMesh->SetVisibility(true, true);
			CurGrantedAbilities = CurOwner->GrantAbilites(CurRangedWeaponData->AbilitiesToGrant);
		}
	}
}
