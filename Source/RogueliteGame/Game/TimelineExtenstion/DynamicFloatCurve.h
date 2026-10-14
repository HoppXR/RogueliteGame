// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveFloat.h"
#include "DynamicFloatCurve.generated.h"

/**
 * 
 */
UCLASS()
class ROGUELITEGAME_API UDynamicFloatCurve : public UCurveFloat
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "DynamicFloatCurve")
	void SetCurveValues(TArray<FVector2D> NewValues);
	
	UFUNCTION(BlueprintCallable, Category = "DynamicFloatCurve")
	static UDynamicFloatCurve* CreateDynamicFloatCurve(UObject* Outer, TArray<FVector2D> InputKeys);
};
