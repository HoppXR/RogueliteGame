#include "WeaponFireController.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "RogueliteGame/Game/ObjectPool/ObjectPool.h"
#include "RogueliteGame/Game/Projectiles/ProjectileBase.h"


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
	BulletDir += FRotator(
		0,
		FMath::FRandRange(CurRangedWeapon->CurXSpreadValues.Min, CurRangedWeapon->CurXSpreadValues.Max), FMath::FRandRange(CurRangedWeapon->CurYSpreadValues.Min, CurRangedWeapon->CurYSpreadValues.Max));
}

void UWeaponFireController::TriggerComponent()
{
	if (OwnerPlayer->GetAbilitySystemComponent()-> HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("CD.Fire"))) 
		|| OwnerPlayer-> GetAbilitySystemComponent()->HasMatchingGameplayTag(FGameplayTag::RequestGameplayTag(FName("CD.Reload"))))
		return;

	UWeaponManager* WeaponManager = OwnerPlayer->GetComponentByClass<UWeaponManager>();
	ARangedWeaponComp* CurRangedWeapon = Cast<ARangedWeaponComp>(WeaponManager->CurWeapon);

	if (CurRangedWeapon->CurAmmo > 0)
	{
		FVector CursorPos = OwnerPlayer->ReturnCursorPosition();

		FRotator BulletDir = UKismetMathLibrary::FindLookAtRotation(OwnerPlayer->GetActorLocation(), CursorPos);

		DrawDebugLine(GetWorld(), OwnerPlayer->GetActorLocation(), CursorPos, FColor::Emerald);

		FTransform SpawnTransform;

		SpawnTransform.SetLocation(WeaponManager->ReturnBulletSpawnPosition());

		SpawnTransform.SetScale3D(FVector::OneVector);

		CurRangedWeapon->SpendAmmo();

		for (int i = 0; i < CurRangedWeapon->CurShotsPerClick; ++i)
		{
			SetBulletSpread(CurRangedWeapon, BulletDir);

			SpawnTransform.SetRotation(FRotator(BulletDir).Quaternion());

			APooledActor* Bullet = 	WeaponManager->ReturnBulletPool()->SpawnFromPool(SpawnTransform);
			
			Cast<AProjectileBase>(Bullet) -> SetProjectileDamage.Broadcast(FDamageInfo(CurRangedWeapon->CheckForCrit()));
		}
		
		FGameplayEffectContextHandle ContextHandle = OwnerPlayer->GetAbilitySystemComponent()->MakeEffectContext();

		FGameplayEffectSpecHandle SpecHandle = OwnerPlayer->GetAbilitySystemComponent()->MakeOutgoingSpec(AttackRate, 1, ContextHandle);

		if (SpecHandle.IsValid())
		{
			auto SpecHandlePointer = SpecHandle.Data.Get();
			
			SpecHandlePointer->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.FireCD"),CurRangedWeapon->CurAttackRate);
			
			OwnerPlayer->GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get(), OwnerPlayer->GetAbilitySystemComponent()->GetPredictionKeyForNewAction());
			UGameplayStatics::PlaySound2D(this, CurRangedWeapon->FireSound);
		}
		else
		{
			GEngine->AddOnScreenDebugMessage(-1, 100.0f, FColor::Black, "Spec Handle is null");
		}

		if (CurRangedWeapon->CurAmmo == 0) OwnerPlayer->Reload();
	}
	if (CurRangedWeapon->CurAmmo == 0) OwnerPlayer->Reload();

}
