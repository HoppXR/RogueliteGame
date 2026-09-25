#pragma once

#include "CoreMinimal.h"
#include "WeaponController.h"
#include "RogueliteGame/Weapons/Bases/RangedWeaponComp.h"
#include "WeaponFireController.generated.h"




UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ROGUELITEGAME_API UWeaponFireController : public UWeaponController
{
	GENERATED_BODY()

public:
	UWeaponFireController();
	
	virtual void BeginPlay() override;
	
	UPROPERTY()
	bool FireCD;
	
	UPROPERTY()
	FTimerHandle FireCDHandle;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh) override;
	
	void SetBulletSpread(ARangedWeaponComp* CurRangedWeapon, FRotator& BulletDir);
	
	virtual void TriggerComponent() override;
	
	void EndCD();
};
