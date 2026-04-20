// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpaceInvadersWeapon.generated.h"


class ASpaceInvadersBullet;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SPACEINVADERS_API USpaceInvadersWeapon : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	USpaceInvadersWeapon();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly)
	float NextValidShotTime = 0;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Stats")
	float FireRate = 0.33f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Stats")
	float Damage = 20.f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Stats")
	float BulletRadius = 10.f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Stats")
	float BulletSpeed = 4000.f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Weapon Stats")
	float BulletHealth = 1.f;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Inputs")
	bool bWantsToShoot;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Bullet")
	TSubclassOf<ASpaceInvadersBullet> BulletClass;
	
	UFUNCTION(BlueprintCallable)
	void ShootBullet();
};
