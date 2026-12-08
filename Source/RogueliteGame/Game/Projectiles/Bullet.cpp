#include "Bullet.h"
#include "GameFramework/ProjectileMovementComponent.h"


ABullet::ABullet()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABullet::BeginPlay()
{
	Super::BeginPlay();
}

void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABullet::SetInUse(bool bInUse)
{
	//GEngine -> AddOnScreenDebugMessage(-1, 1.0f ,FColor::Blue, FString::Printf(TEXT("ProjSpeed: %hhd"), bInUse));
	Super::SetInUse(bInUse);
	if (bInUse)
	{
		//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f ,FColor::Blue, FString::Printf(TEXT("ProjSpeed: %f"), BulletSpeed));

		//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f , FColor::Blue, "SetVelo");
		ProjectileMovement->Velocity = GetActorForwardVector() * ProjectileSpeed;
	//	ProjectileMovement->Velocity.Z = 0.0f;
	}
	else
	{
		ProjectileMovement->Velocity = FVector::ZeroVector;
	}
}

