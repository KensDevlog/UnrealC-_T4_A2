// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersBullet.h"

#include "Components/SphereComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/ProjectileMovementComponent.h"


// Sets default values
ASpaceInvadersBullet::ASpaceInvadersBullet()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Collision Component"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->SetSphereRadius(10.f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionComponent->SetNotifyRigidBodyCollision(true);
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	MeshComponent->SetupAttachment(CollisionComponent);
	
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement"));
	ProjectileMovement->UpdatedComponent = CollisionComponent;
	ProjectileMovement->InitialSpeed = 4000.f;
	ProjectileMovement->MaxSpeed = 4000.f;
}

// Called when the game starts or when spawned
void ASpaceInvadersBullet::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(
		LifetimeHandle,
		[this](){Destroy();},
		Lifetime,
		false);
}

// Called every frame
void ASpaceInvadersBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASpaceInvadersBullet::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp,
	bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Bullet Hitting"));
	if (AActor* HitActor = Cast<AActor>(Other))
	{
		FPointDamageEvent DamageEvent;
		DamageEvent.HitInfo = Hit;
		DamageEvent.ShotDirection = GetVelocity().GetSafeNormal();
		DamageEvent.DamageTypeClass = UDamageType::StaticClass();
		
		HitActor->TakeDamage(Damage, DamageEvent, InstigatorController, this);
	}
	TakeDamage(10.f, FPointDamageEvent(), nullptr, nullptr);
}

float ASpaceInvadersBullet::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	Health = FMath::Clamp(Health - ActualDamage, 0.f, 100.f);
	
	if (Health <= 0.f)
	{
		Destroy();
	}

	return ActualDamage;
}

