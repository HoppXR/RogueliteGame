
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

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void SetUpController(APlayerCharacterBase* Owner, USkeletalMeshComponent* OwnerSkeletalMesh) override;
	
	virtual void TriggerComponent() override;
};
