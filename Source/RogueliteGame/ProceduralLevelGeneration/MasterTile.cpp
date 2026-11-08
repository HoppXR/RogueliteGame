#include "MasterTile.h"

AMasterTile::AMasterTile()
{
	PrimaryActorTick.bCanEverTick = false;

	// Organization folder setup
	DefaultRootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Default Root Component"));
	RootComponent = DefaultRootComponent;
	DefaultFolder = CreateDefaultSubobject<USceneComponent>(TEXT("Default Folder"));
	DefaultFolder->SetupAttachment(DefaultRootComponent);
	OverlapFolder = CreateDefaultSubobject<USceneComponent>(TEXT("Overlap Folder"));
	OverlapFolder->SetupAttachment(DefaultFolder);
	GeometryFolder = CreateDefaultSubobject<USceneComponent>(TEXT("Geometry Folder"));
	GeometryFolder->SetupAttachment(DefaultFolder);
	ExitsFolder = CreateDefaultSubobject<USceneComponent>(TEXT("Exits Folder"));
	ExitsFolder->SetupAttachment(DefaultFolder);
	SpawnPointsFolder = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Points Folder"));
	SpawnPointsFolder->SetupAttachment(DefaultFolder);
}