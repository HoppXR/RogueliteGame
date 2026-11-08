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
	float DamageAmount = 0.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDamageType DamageType = EDamageType::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EDamageResponse DamageResponse = EDamageResponse::None;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldDamageInvulnerable = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeBlocked = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanBeParried = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldForceInterrupt = false;
};
