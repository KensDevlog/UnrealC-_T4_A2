// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersWeapon.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Public/SpaceInvadersBullet.h"


// Sets default values for this component's properties
USpaceInvadersWeapon::USpaceInvadersWeapon()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void USpaceInvadersWeapon::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void USpaceInvadersWeapon::TickComponent(float DeltaTime, ELevelTick TickType,
                                         FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bWantsToShoot) return;
	if (NextValidShotTime > GetWorld()->GetTimeSeconds()) return;
	
	ShootBullet();
	NextValidShotTime = GetWorld()->GetTimeSeconds() + FireRate;
}

void USpaceInvadersWeapon::ShootBullet()
{
	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Bang!"));
	if (!BulletClass) return;
	UWorld* World = GetWorld();
	if (!World) return;
	
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = Cast<APawn>(GetOwner());
	SpawnParams.Owner = GetOwner();
	
	ASpaceInvadersBullet* Bullet = World->SpawnActorDeferred<ASpaceInvadersBullet>(
		BulletClass,
		FTransform(GetOwner()->GetActorRotation(), GetOwner()->GetActorLocation() + GetOwner()->GetActorForwardVector() * 100.f),
		GetOwner(),
		Cast<APawn>(GetOwner()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

	if (Bullet)
	{
		Bullet->Damage = Damage;
		Bullet->Health = BulletHealth;
		Bullet->ProjectileMovement->InitialSpeed = BulletSpeed;
		Bullet->ProjectileMovement->MaxSpeed = BulletSpeed;
		Bullet->CollisionComponent->SetSphereRadius(BulletRadius);
		UGameplayStatics::FinishSpawningActor(Bullet, Bullet->GetActorTransform());
	}
}

