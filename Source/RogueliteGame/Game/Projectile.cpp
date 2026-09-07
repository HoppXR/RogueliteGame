// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"


// Sets default values
AProjectile::AProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement") );
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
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
		ProjectileMovement->Velocity = this -> GetActorForwardVector() * BulletSpeed;;
	

	}
	else
	{
		 ProjectileMovement->Velocity =  FVector::ZeroVector;

	}
	
}

