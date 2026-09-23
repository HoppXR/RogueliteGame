#pragma once

#include "CoreMinimal.h"
#include "HealthSystemStruct.h"
#include "Components/ActorComponent.h"
#include "HealthSystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBlocked, bool, bCanBeParried);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInterrupt, EDamageResponse, DamageResponse);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ROGUELITEGAME_API UHealthSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHealthSystemComponent();
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnBlocked OnBlocked;
	
	UPROPERTY(BlueprintAssignable, Category = "HealthSystem|Delegates")
	FOnInterrupt OnInterrupt;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	float Health;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	float MaxHealth;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	bool bIsInvulnerable;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	bool bIsDead;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	bool bIsInterruptable;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HealthSystem|Properties")
	bool bIsBlocking;
	
	UFUNCTION(BlueprintCallable)
	float Heal(float HealAmount);
	
	UFUNCTION(BlueprintCallable)
	bool TakeDamage(FDamageInfo DamageInfo);
};
