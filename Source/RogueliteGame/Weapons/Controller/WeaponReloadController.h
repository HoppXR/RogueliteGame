#pragma once

#include "CoreMinimal.h"
#include "WeaponController.h"
#include "WeaponReloadController.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ROGUELITEGAME_API UWeaponReloadController : public UWeaponController
{
	GENERATED_BODY()

public:
	UWeaponReloadController();

	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh) override;
	
	virtual void TriggerComponent() override;
	
	
	
	
	UFUNCTION(BlueprintCallable)
	void ReloadMag(ARangedWeaponComp* CurWeapon);
};