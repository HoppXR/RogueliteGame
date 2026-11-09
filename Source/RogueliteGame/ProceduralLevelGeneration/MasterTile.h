#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MasterTile.generated.h"

UCLASS()
class ROGUELITEGAME_API AMasterTile : public AActor
{
	GENERATED_BODY()
	
public:
	AMasterTile();

	UPROPERTY(BlueprintReadOnly, Category = "Folders")
	TObjectPtr<USceneComponent> DefaultRootComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Folders")
	TObjectPtr<USceneComponent> DefaultFolder;
	
	UPROPERTY(BlueprintReadOnly, Category = "Folders")
	TObjectPtr<USceneComponent> OverlapFolder;
	
	UPROPERTY(BlueprintReadOnly, Category = "Folders")
	TObjectPtr<USceneComponent> GeometryFolder;
	
	UPROPERTY(BlueprintReadOnly, Category = "Folders")
	TObjectPtr<USceneComponent> ExitsFolder;
	
	UPROPERTY(BlueprintReadOnly, Category = "Folders")
	TObjectPtr<USceneComponent> SpawnPointsFolder;
};