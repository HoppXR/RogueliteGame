
#pragma once

#include "CoreMinimal.h"
#include "WeaponController.h"
#include "WeaponMeleeController.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ROGUELITEGAME_API UWeaponMeleeController : public UWeaponController
{
	GENERATED_BODY()

public:
	UWeaponMeleeController();

	virtual void BeginPlay() override;

	virtual void SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh) override;

	virtual void TriggerComponent() override;

	

};
