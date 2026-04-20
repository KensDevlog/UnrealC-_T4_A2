// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpaceInvadersBullet.generated.h"

class USphereComponent;
class UProjectileMovementComponent;

UCLASS()
class SPACEINVADERS_API ASpaceInvadersBullet : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASpaceInvadersBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Movement)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Collision")
	TObjectPtr<USphereComponent> CollisionComponent;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Bullet Stats")
	float Damage = 10.f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Bullet Stats")
	float Health = 1.f;
	
	UPROPERTY()
	float Lifetime = 10.f;
	
	virtual void NotifyHit(
		UPrimitiveComponent* MyComp,
		AActor* Other,
		UPrimitiveComponent* OtherComp,
		bool bSelfMoved,
		FVector HitLocation,
		FVector HitNormal,
		FVector NormalImpulse,
		const FHitResult& Hit
	) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	UPROPERTY()
	TObjectPtr<AController> InstigatorController;
	
	FTimerHandle LifetimeHandle;
};
