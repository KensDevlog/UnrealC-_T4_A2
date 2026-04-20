// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpaceInvadersEnemy.generated.h"

class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class SPACEINVADERS_API ASpaceInvadersEnemy : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASpaceInvadersEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<USphereComponent> CollisionComponent;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float Damage = 25.f;
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float Health = 5.f;
	
	
	virtual void NotifyHit(class UPrimitiveComponent* MyComp, AActor* Other, class UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
	float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator,
	                 AActor* DamageCauser);


	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	float Lifetime;
	
	FTimerHandle LifetimeHandle;
};
