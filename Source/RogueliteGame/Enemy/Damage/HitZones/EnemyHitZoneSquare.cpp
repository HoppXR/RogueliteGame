#include "EnemyHitZoneSquare.h"
#include "Components/BoxComponent.h"

AEnemyHitZoneSquare::AEnemyHitZoneSquare()
{
	HitZoneCollision = CreateDefaultSubobject<UBoxComponent>("HitZoneBox");
	HitZoneCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(HitZoneCollision);
	
	HitZoneIndicatorMesh->SetupAttachment(HitZoneCollision);
}
