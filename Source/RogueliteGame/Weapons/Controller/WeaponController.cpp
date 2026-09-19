#include "WeaponController.h"


UWeaponController::UWeaponController()
{
	
	PrimaryComponentTick.bCanEverTick = true;

	
}

void UWeaponController::BeginPlay()
{
	Super::BeginPlay();
	
}

void UWeaponController::TickComponent(float DeltaTime, ELevelTick TickType,
                                      FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

void UWeaponController::SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh)
{
	OSkeletalMesh = OwnerSkeletalMesh; 
	OwnerPlayer = OwnerBase;
}



