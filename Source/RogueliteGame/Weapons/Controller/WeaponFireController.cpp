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
	
	if (FireCD || OwnerPlayer->AbilitySystemComponent->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("CD.Reload")))) return;

	UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>();
	ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(WeaponManager->CurWeapon);
	
	
	
	if (CurRangedWeapon->CurAmmo > 0)
	{
		
		FRotator BulletDir = UKismetMathLibrary::FindLookAtRotation(FVector(WeaponManager->ReturnBulletSpawnPosition().X , WeaponManager->ReturnBulletSpawnPosition().Y, 0), OwnerPlayer->ReturnCursorPosition());

		FTransform SpawnTransform;

		SpawnTransform.SetLocation(WeaponManager->ReturnBulletSpawnPosition());

		SpawnTransform.SetScale3D(FVector::OneVector);	
	
		CurRangedWeapon->SpendAmmo();
		
		for (int i = 0; i < CurRangedWeapon->CurShotsPerClick ; ++i)
		{
			SetBulletSpread(CurRangedWeapon, BulletDir);
			SpawnTransform.SetRotation(FRotator(BulletDir ).Quaternion());
			WeaponManager->ReturnBulletPool()->SpawnFromPool(SpawnTransform);
		}
			GetWorld()->GetTimerManager().SetTimer(FireCDHandle, this, &UWeaponFireController::EndCD,
			                                       CurRangedWeapon->CurAttackRate, false);
		FireCD = true;
	}
	else
	{
		OwnerPlayer->Reload();
	}
}

void UWeaponFireController::EndCD()
{
	GetWorld()->GetTimerManager().ClearTimer(FireCDHandle);
	FireCD = false;
}
