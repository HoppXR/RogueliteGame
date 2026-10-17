#pragma once

#include "CoreMinimal.h"
#include "HealthSystemTypes.generated.h"

UENUM(BlueprintType)
enum class EDamageType : uint8
{
	None UMETA(DisplayName = "None"),
	Melee UMETA(DisplayName = "Melee"),
	Projectile UMETA(DisplayName = "Projectile"),
	Explosion UMETA(DisplayName = "Explosion"),
	Environment UMETA(DisplayName = "Environment")
};

UENUM(BlueprintType)
enum class EDamageResponse : uint8
{
	None UMETA(DisplayName = "None"),
	HitReaction UMETA(DisplayName = "HitReaction"),
	Stagger UMETA(DisplayName = "Stagger"),
	Stun UMETA(DisplayName = "Stun"),
	Knockback UMETA(DisplayName = "Knockback")
};

USTRUCT(BlueprintType)
struct FDamageInfo
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageAmount;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDamageType DamageType;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDamageResponse DamageResponse;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldDamageInvulnerable;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeBlocked;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeParried;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldForceInterrupt;
};
