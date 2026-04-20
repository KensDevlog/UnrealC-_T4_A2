// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpaceInvadersEnemySpawner.generated.h"

class ASpaceInvadersEnemy;
class UBoxComponent;

UCLASS()
class SPACEINVADERS_API ASpaceInvadersEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASpaceInvadersEnemySpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	float TimeOfNextSpawn;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UBoxComponent> SpawnBounds;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TSubclassOf<ASpaceInvadersEnemy> EnemyToSpawn;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float MinSpawnTime = 1.f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float MaxSpawnTime = 3.f;
	
	UFUNCTION(BlueprintCallable)
	void SpawnEnemyWithinBounds();
	
	UFUNCTION(BlueprintCallable)
	FVector GetRandomPositionWithinBounds();
};
