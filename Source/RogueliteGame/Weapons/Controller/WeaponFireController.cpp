#include "WeaponFireController.h"

#include "Kismet/KismetMathLibrary.h"


UWeaponFireController::UWeaponFireController()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UWeaponFireController::BeginPlay()
{
	Super::BeginPlay();
}


void UWeaponFireController::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UWeaponFireController::SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	Super::SetUpController(Owner, OwnerSkeletalMesh);
}

void UWeaponFireController::SetBulletSpread(ARangedWeaponComp* CurRangedWeapon, FRotator& BulletDir)
{
	BulletDir += FRotator(FMath::FRandRange(CurRangedWeapon->CurXSpreadValues.Min,CurRangedWeapon->CurXSpreadValues.Max),FMath::FRandRange(CurRangedWeapon->CurYSpreadValues.Min,CurRangedWeapon->CurYSpreadValues.Max),0.0f);
}

void UWeaponFireController::TriggerComponent()
{
	// FGameplayEventData Data;
	// if (UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>(); OwnerPlayer->
	// 	GetAbilitySystemComponent() && WeaponManager)
	// {
	// 	Data.Target = WeaponManager->CurWeapon;
	// 	Data.EventTag = FGameplayTag::RequestGameplayTag(FName("Event.Weapons.Fire"));
	// 	Data.OptionalObject = WeaponManager;
	// 	OwnerPlayer->GetAbilitySystemComponent()->HandleGameplayEvent(Data.EventTag, &Data);
	// }

	if (FireCD) return;

	UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>();
	ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(WeaponManager->CurWeapon);
	
	UObjectPool* Pool = WeaponManager->BulletPool->FindObjectPool(CurRangedWeapon->CurNormalBullet);
	FVector BulletSpawnLocation = CurRangedWeapon->CurWeaponTempMesh->GetSocketLocation(CurRangedWeapon->MuzzleSocket);
	
	FRotator BulletDir =  UKismetMathLibrary::FindLookAtRotation(FVector(BulletSpawnLocation.X,BulletSpawnLocation.Y,0), OwnerPlayer->ReturnCursorPosition());
	
	FTransform SpawnTransform;
	SpawnTransform.SetLocation(FVector(BulletSpawnLocation)); 
	SpawnTransform.SetScale3D(FVector(1.0f, 1.0f, 1.0f));
	
	if (CurRangedWeapon->CurAmmo > 0)
	{
		CurRangedWeapon->SpendAmmo();
		
		for (int i = 0; i < CurRangedWeapon->CurShotsPerClick ; ++i)
		{
			// += FRotator(FMath::FRandRange(-4.0f,4.0f),FMath::FRandRange(-0.5f,1.0f),0.0f)
			
			SetBulletSpread(CurRangedWeapon, BulletDir);
			SpawnTransform.SetRotation(FRotator(BulletDir ).Quaternion());
			Pool->SpawnFromPool(SpawnTransform);
		}
			GetWorld()->GetTimerManager().SetTimer(FireCDHandle, this, &UWeaponFireController::EndCD,
			                                       CurRangedWeapon->CurAttackRate, false);
		FireCD = true;
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, "Out of Ammo");
	}
}

void UWeaponFireController::EndCD()
{
	GetWorld()->GetTimerManager().ClearTimer(FireCDHandle);
	FireCD = false;
}
