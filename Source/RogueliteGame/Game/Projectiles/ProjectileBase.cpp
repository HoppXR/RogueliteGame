#include "ProjectileBase.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovement"));
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(FName("BoxCollider"));
	BoxCollider->SetCollisionProfileName(FName("OverlapAllDynamic"));
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMesh->SetupAttachment(BoxCollider);
}

void AProjectileBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	ProjectileMovement->MaxSpeed = ProjectileSpeed;
	ProjectileMovement->InitialSpeed = ProjectileSpeed;
	ProjectileMovement->ProjectileGravityScale = GravityScale;
}

void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}