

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


void UWeaponManager::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimer(DelayTimerHandle, this, &UWeaponManager::Delay, 5.0f, false, 0.0f);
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
		CurOwner->UILink->PlayerHudUi -> WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);

	}
	else
	{
		UnequipWeapon();
		SetCurWeaponData(SelectedWeapon);

	}
}

void UWeaponManager::CheckSlotForWeapon(ABaseWeaponComp* SlotToCheck)
{
	if (SlotToCheck == nullptr)
	{
		UnequipWeapon();
		CurOwner->UILink->PlayerHudUi -> WeaponDetailPanel -> SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		EquipSelectedWeapon(SlotToCheck);
	}
}

void UWeaponManager::EquipWeaponFromInv(int SelectedWeapon)
{
	// GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan,
	//                                 FString::Printf(TEXT("Weapons Equipped: %d"), CurrentEquippedWeapons.Num()));
	
	switch (SelectedWeapon)
	{
	case 0:
		CheckSlotForWeapon(PrimarySlot);
		break;

	case 1:
		CheckSlotForWeapon(SecondarySlot);
		break;

	case 2:
		CheckSlotForWeapon(MeleeSlot);
		break;

	default:
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "Error out of bounds, selected weapon");
	}
	
	
}

void UWeaponManager::AddWeapon(TSubclassOf<ABaseWeaponComp> WeaponToAdd)
{
	if (!WeaponToAdd)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invaild Weapon to add"));
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = CurOwner;
	bool bIsRanged = false;


	ABaseWeaponComp* TempWeapon = GetWorld()->SpawnActor<ABaseWeaponComp>(
		WeaponToAdd, FVector::ZeroVector, FRotator::ZeroRotator,
		SpawnParams);

	if (TempWeapon)
	{
		bIsRanged = CheckWeaponType(TempWeapon);
	}

	;




	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,
	                                EAttachmentRule::SnapToTarget, true);
	EWeaponType TempType = {};

	if (bIsRanged)
	{
		ARangedWeaponComp* TempRangedComp = Cast<ARangedWeaponComp>(TempWeapon);
		auto Debug = TempWeapon->AttachToComponent(CurOwner->GetMesh(), Rules, TempRangedComp->CurWeaponSocket);
		GEngine->AddOnScreenDebugMessage(-1, 1000.0f, FColor::Cyan,FString::Printf(TEXT("Socketed %hhd"), Debug));
		TempType = TempRangedComp->CurWeaponType;
	}


	GEngine->AddOnScreenDebugMessage(-1, 100.0f, FColor::Cyan, TempWeapon->GetName());

	GEngine->AddOnScreenDebugMessage(-1, 100.0f, FColor::Cyan,FString::Printf(TEXT("Weapon Type %hhd"), TempWeapon->CurWeaponType));
	
	
	/** Note: if more weapons are added, a replacement system to swap a new item with the old must be added 
	 *  This is only possible here 
	 */
	switch (TempType)
	{
	case EWeaponType::Primary:
		PrimarySlot = TempWeapon;
		break;
	case EWeaponType::Secondary:
		SecondarySlot = TempWeapon;
		break;
	case EWeaponType::Melee:
		MeleeSlot = TempWeapon;
		break;
	default:
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan,
		                                 "Weapon Type is null on this weapon, check the data asset");
	}
	TempWeapon->CurWeaponTempMesh->SetVisibility(false, true);

}

void UWeaponManager::SetCurWeaponData(ABaseWeaponComp* Weapon)
{
	CurWeapon = Weapon;
	CurWeaponMesh = CurWeapon->CurWeaponTempMesh;
	if (CurWeapon)
	{
		CurOwner->LevelUpHandler->LinkCurWeapon.Broadcast(CurWeapon);
	
		CurOwner->UILink->PlayerHudUi-> WeaponDetailPanel -> SetVisibility(ESlateVisibility::Visible);
	
		if (CurWeapon->Implements<URangedWeapon>())
		{
			ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(CurWeapon);
			CurOwner->UILink->UpdateAmmoUI(CurRangedWeapon->CurAmmo,CurRangedWeapon->CurReserveAmmo );
		}
		CheckWeaponType(CurWeapon);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "CurWeapon inval");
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
	//	AddWeapon(PistolClass);
		AddWeapon(ShotgunClass);

		if (AObjectPoolManager* FoundObjectPoolManager = Cast<AObjectPoolManager>(
			UGameplayStatics::GetActorOfClass(this, AObjectPoolManager :: StaticClass())))
		{
			BulletPool = FoundObjectPoolManager;
		}
	}
}

bool UWeaponManager::CheckWeaponType(ABaseWeaponComp* SelectedWeapon)
{
	if (!SelectedWeapon)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "SelectedWeapon inval");
		return false;
	}
	if (SelectedWeapon->Implements<URangedWeapon>())
	{
		CurRangedWeaponData = Cast<ARangedWeaponComp>(SelectedWeapon)->RangedWeaponData;
		if (CurWeapon)
		{
			CurWeaponMesh->SetVisibility(true, true);
			CurGrantedAbilities = CurOwner->GrantAbilites(CurRangedWeaponData->AbilitiesToGrant);
		}
		return true;
	}
	return false;
}
