// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersEnemy.h"

#include "AudioMixerBlueprintLibrary.h"
#include "Components/SphereComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Interfaces/IHttpResponse.h"
#include "Public/SpaceInvadersPlayer.h"


// Sets default values
ASpaceInvadersEnemy::ASpaceInvadersEnemy()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Collision Component"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->SetCollisionProfileName(TEXT("Pawn"));
	CollisionComponent->SetNotifyRigidBodyCollision(true);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement Component"));
	ProjectileMovementComponent->UpdatedComponent = RootComponent;
	ProjectileMovementComponent->InitialSpeed = 1000.f;
	ProjectileMovementComponent->MaxSpeed = 1000.f;
	
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh Component"));
	StaticMeshComponent->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ASpaceInvadersEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorldTimerManager().SetTimer(
		LifetimeHandle,
		[this](){Destroy();},
		Lifetime,
		false);
}

// Called every frame
void ASpaceInvadersEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASpaceInvadersEnemy::NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other,
	class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal,
	FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
	
	if (ASpaceInvadersPlayer* PlayerHit = Cast<ASpaceInvadersPlayer>(Other))
	{
		FPointDamageEvent DamageEvent;
		DamageEvent.HitInfo = Hit;
		DamageEvent.ShotDirection = GetVelocity().GetSafeNormal();
		DamageEvent.DamageTypeClass = UDamageType::StaticClass();
		
		PlayerHit->TakeDamage(Damage, DamageEvent, nullptr, this);
	}
	Destroy();
}

float ASpaceInvadersEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	Health -= ActualDamage;
	if (Health <= 0.f) Destroy();
	return ActualDamage;
}
