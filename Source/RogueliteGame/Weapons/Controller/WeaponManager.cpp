#include "WeaponManager.h"
#include "RogueliteGame/Game/CustomGameInstance.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "RogueliteGame/Game/ObjectPool/ObjectPoolManager.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "RogueliteGame/Interfaces/MeleeWeaponInterface.h"
#include "RogueliteGame/Weapons/Bases/MeleeWeaponComp.h"
#include "RogueliteGame/Weapons/Data/Base/BaseWeaponDataAsset.h"
#include "RogueliteGame/Weapons/Data/Base/RangedWeaponDataAsset.h"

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
	if (SelectedWeapon != CurWeapon)
	{
		UnequipWeapon();
		SetCurWeaponData(SelectedWeapon);
		CurOwner->UILink->UpdateEquippedHighlight.Broadcast(SelectedWeapon->WeaponData->IndexVal, false);
		CurOwner->UILink-> SetCrosshairSprite();
		CurOwner->UILink-> ChangeCrosshairSprite(SelectedWeapon->WeaponData->WeaponCursor,true);
	}

}

void UWeaponManager::CheckSlotForWeapon(ABaseWeaponComp* SlotToCheck)
{
	if (SlotToCheck != nullptr)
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
	
	ABaseWeaponComp* TempWeapon = GetWorld()->SpawnActor<ABaseWeaponComp>(WeaponToAdd, CurOwner->GetActorLocation(), FRotator::ZeroRotator,SpawnParams);

	if (TempWeapon)
	{
	  CheckWeaponType(TempWeapon);
	}
	
	FAttachmentTransformRules Rules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget,EAttachmentRule::SnapToTarget, true);

	auto Debug = TempWeapon->AttachToComponent(CurOwner->GetMesh(), Rules, TempWeapon->CurWeaponSocket);
	GEngine->AddOnScreenDebugMessage(-1, 1000.0f, FColor::Cyan, FString::Printf(TEXT("Socketed %hhd"), Debug));
	
	GEngine->AddOnScreenDebugMessage(-1, 100.0f, FColor::Cyan, TempWeapon->GetName());

	GEngine->AddOnScreenDebugMessage(-1, 100.0f, FColor::Cyan,FString::Printf(TEXT("Weapon Type %hhd"), TempWeapon->CurWeaponType));
	
	/** Note: if more weapons are added, a replacement system to swap a new item with the old must be added 
	 *  This is only possible here 
	 */
	switch (TempWeapon->CurWeaponType)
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
	TempWeapon->WeaponTempMesh->SetVisibility(false, true);
}

void UWeaponManager::SetCurWeaponData(ABaseWeaponComp* Weapon)
{
	CurWeapon = Weapon;

	CurWeaponMesh = CurWeapon->WeaponTempMesh;
	if (CurWeapon)
	{
		CurOwner->LevelUpHandler->LinkCurWeapon.Broadcast(CurWeapon);
		CurOwner->UpdateModifiers.Broadcast(CurWeapon->WeaponUpgradeData, CurWeapon);
		CurOwner->UILink->ShowAmmoCounterText.Broadcast(true);
		if (CurWeapon->Implements<URangedWeaponInterface>())
		{
			ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(CurWeapon);
			CurOwner->UILink->ShowAmmoCounterText.Broadcast(true);
			CurOwner->UpdateAmmo.Broadcast(CurRangedWeapon->RangedWeaponData->bHasInfiniteReserves,CurRangedWeapon->CurAmmo,CurRangedWeapon->CurReserveAmmo );
		}
		else
		{
			CurOwner->UILink->ShowAmmoCounterText.Broadcast(false);
		}
		
		CurWeaponMesh->SetVisibility(true, true);
		CurGrantedAbilities = CurOwner->GrantAbilites(Weapon->WeaponData->AbilitiesToGrant);	
		CurOwner->UILink->UpdateExpBar.Broadcast(CurWeapon->CurWeaponExp, CurWeapon->CurExpForNextLevel);
		
		/** For Weapon Pose Animations **/
		switch (CurWeapon->CurWeaponType)
		{
		case EWeaponType::Primary:
			CurOwner->EquippedWeaponType = EWeaponType::Primary;
			break;
		case EWeaponType::Secondary:
			CurOwner->EquippedWeaponType = EWeaponType::Secondary;
			break;
		case EWeaponType::Melee:
			CurOwner->EquippedWeaponType = EWeaponType::Melee;
			break;
		default:
			GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan,
											 "Weapon Type is null on this weapon, check the data asset");
		}
		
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
		CurOwner->UILink->UpdateEquippedHighlight.Broadcast(CurWeapon->WeaponData->IndexVal, true);
		CurWeaponMesh->SetVisibility(false, true);
		CurWeapon = nullptr;
		CurWeaponMesh = nullptr;
		CurOwner->RemoveAbilites(CurGrantedAbilities);
	}
}

void UWeaponManager::Delay()
{
	if (UCustomGameInstance::GetCustomGameInstance())
	{
		CurOwner = UCustomGameInstance::GetMainPlayer();
		AddWeapon(SwordClass);
		AddWeapon(PistolClass);
		AddWeapon(ShotgunClass);
		BulletPool = UCustomGameInstance::GetPoolManager();
		EquipSelectedWeapon(PrimarySlot);
		CurOwner->UILink->SetUpStatDisplay.Broadcast();
	}
}

bool UWeaponManager::CheckWeaponType(ABaseWeaponComp* SelectedWeapon)
{
	if (!SelectedWeapon)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "SelectedWeapon inval");
		return false;
	}
	if (SelectedWeapon->Implements<URangedWeaponInterface>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "SelectedWeapon is Ranged");
		return true;
	}
	if (SelectedWeapon->Implements<UMeleeWeaponInterface>())
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Cyan, "SelectedWeapon is Melee");
		return false;
	}
	GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Magenta, "SelectedWeapon is neither check code, this shouldn't happen");
	return false;
}

UObjectPool* UWeaponManager::ReturnBulletPool()
{
	UObjectPool* SafetyCheck = BulletPool->FindObjectPool(Cast<ARangedWeaponComp>(CurWeapon) ->CurNormalBullet);;

	if (SafetyCheck == nullptr) return nullptr;

	return SafetyCheck;
	
}

FVector UWeaponManager::ReturnBulletSpawnPosition()
{
	auto SafetyCheck = CurWeapon -> WeaponTempMesh->GetSocketLocation(Cast<ARangedWeaponComp>(CurWeapon)->MuzzleSocket);
	return SafetyCheck ;
}
