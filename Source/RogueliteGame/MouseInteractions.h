// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MouseInteractions.generated.h"
/**
 * 
 */

USTRUCT(BlueprintType, Blueprintable)
struct FHoverOverProperties   
{
	
	GENERATED_BODY()
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FLinearColor HoverColor = FLinearColor::White;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	bool bHasBindedColor = false;
	

	
};
