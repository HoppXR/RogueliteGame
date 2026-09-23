#pragma once

#include "CoreMinimal.h"
#include "HealthSystemEnums.h"
#include "HealthSystemStruct.generated.h"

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
