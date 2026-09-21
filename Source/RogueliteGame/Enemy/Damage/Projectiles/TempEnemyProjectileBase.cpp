#include "TempEnemyProjectileBase.h"

ATempEnemyProjectileBase::ATempEnemyProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovement"));
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(FName("BoxCollider"));
	BoxCollider->SetCollisionProfileName(FName("OverlapAllDynamic"));
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMesh->SetupAttachment(BoxCollider);
}

void ATempEnemyProjectileBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	ProjectileMovement->MaxSpeed = Speed;
	ProjectileMovement->InitialSpeed = Speed;
	ProjectileMovement->ProjectileGravityScale = GravityScale;
	
	SetLifeSpan(5.f);
}

void ATempEnemyProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}