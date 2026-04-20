// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersEnemySpawner.h"

#include "Components/BoxComponent.h"
#include "Public/SpaceInvadersEnemy.h"


// Sets default values
ASpaceInvadersEnemySpawner::ASpaceInvadersEnemySpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SpawnBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnBounds"));
	SpawnBounds->SetCollisionProfileName(TEXT("NoCollision"));
	SetRootComponent(SpawnBounds);
}

// Called when the game starts or when spawned
void ASpaceInvadersEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASpaceInvadersEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (TimeOfNextSpawn > GetWorld()->GetTimeSeconds()) return;
	
	SpawnEnemyWithinBounds();
	TimeOfNextSpawn = GetWorld()->GetTimeSeconds() + FMath::FRandRange(MinSpawnTime, MaxSpawnTime);
}

void ASpaceInvadersEnemySpawner::SpawnEnemyWithinBounds()
{
	if (!EnemyToSpawn) return;
	UWorld* World = GetWorld();
	if (!World) return;
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	
	World->SpawnActor<ASpaceInvadersEnemy>(
		EnemyToSpawn,
		GetRandomPositionWithinBounds(),
		GetActorRotation(),
		SpawnParams);
}

FVector ASpaceInvadersEnemySpawner::GetRandomPositionWithinBounds()
{
	FVector Origin = SpawnBounds->GetComponentLocation();
	FVector Extent = SpawnBounds->GetScaledBoxExtent(); // half-size in each axis

	FVector RandomPoint = FMath::RandPointInBox(FBox(Origin - Extent, Origin + Extent));
	return RandomPoint;
}

