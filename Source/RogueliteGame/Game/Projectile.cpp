

#include "Projectile.h"


AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AProjectile::SetInUse(bool bInUse)
{
	//GEngine -> AddOnScreenDebugMessage(-1, 1.0f ,FColor::Blue, FString::Printf(TEXT("ProjSpeed: %hhd"), bInUse));
	Super::SetInUse(bInUse);
	if (bInUse)
	{
		//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f ,FColor::Blue, FString::Printf(TEXT("ProjSpeed: %f"), BulletSpeed));

		//	GEngine -> AddOnScreenDebugMessage(-1, 1.0f , FColor::Blue, "SetVelo");
		ProjectileMovement->Velocity = this->GetActorForwardVector() * BulletSpeed;;
	}
	else
	{
		ProjectileMovement->Velocity = FVector::ZeroVector;
	}
}

