#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RogueliteGame/GameplayAbilitySystem/Characters/PlayerCharacterBase.h"
#include "WeaponController.generated.h"

class UGameplayEffect;

UCLASS(BlueprintType, Blueprintable)
class ROGUELITEGAME_API UWeaponController : public UActorComponent
{
	GENERATED_BODY()

public:
	UWeaponController();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	APlayerCharacterBase* OwnerPlayer;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Weapon Controller")
	USkeletalMeshComponent* SkeletalMesh;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> AttackRate;
	
	virtual void BeginPlay() override;
	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable)
	virtual void SetUpController(APlayerCharacterBase* OwnerBase, USkeletalMeshComponent* OwnerSkeletalMesh);

	UFUNCTION(BlueprintCallable)
	virtual void TriggerComponent();
};
