#include "ProjectileBase.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "RogueliteGame/HealthSystem/DamageableInterface.h"

void AProjectileBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor->Implements<UDamageableInterface>())
	{
		IDamageableInterface::Execute_TakeDamage(OtherActor,ProjectileDamageInfo );
		ReturnToPool();
	}
	if (OtherActor->ActorHasTag(FName("Terrain")))
	{
		ReturnToPool();
	}
}

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(FName("ProjectileMovement"));
	BoxCollider = CreateDefaultSubobject<UBoxComponent>(FName("BoxCollider"));
	BoxCollider->SetCollisionProfileName(FName("OverlapAllDynamic"));
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("StaticMesh"));
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMesh->SetupAttachment(BoxCollider);
	
	BoxCollider -> OnComponentBeginOverlap.AddUniqueDynamic(this, &AProjectileBase::OnOverlapBegin);
	SetProjectileDamage.AddUniqueDynamic(this, &AProjectileBase::SetDamage);
	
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

void AProjectileBase::SetDamage(FDamageInfo  DamageInfo)
{
	ProjectileDamageInfo = DamageInfo;
}
