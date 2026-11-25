// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Class.h"
#include "HelperStructs.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UHelperStructs : public UStruct
{
	GENERATED_BODY()
};
USTRUCT(BlueprintType)
struct FMinMaxValues
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	float Min = 0;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	float Max = 0;
};