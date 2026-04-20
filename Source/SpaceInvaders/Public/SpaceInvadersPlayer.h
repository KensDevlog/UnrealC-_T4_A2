// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SpaceInvadersPlayer.generated.h"

struct FInputActionValue;
class UBoxComponent;
class USpringArmComponent;
class USpaceInvadersWeapon;
class UInputMappingContext;
class UCameraComponent;
class UInputAction;
class USpaceInvadersPlayerMovementComponent;

UCLASS()
class SPACEINVADERS_API ASpaceInvadersPlayer : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ASpaceInvadersPlayer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Movement)
	USpaceInvadersPlayerMovementComponent* MovementComponent;
	
	// Inputs
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Input")
	const TObjectPtr<UInputMappingContext> DefaultMappingContext;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveInputAction;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> ShootInputAction;
	
	// Stats
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stats")
	float MaxHealth = 100.f;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stats")
	float CurrentHealth = 0.f;
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Stats")
	float MoveSpeed = 200.f;
	
	// Mesh
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> MeshComponent;
	
	// Collision
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Collision")
	TObjectPtr<UBoxComponent> CollisionComponent;
	
	// Camera
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Camera")\
	TObjectPtr<USpringArmComponent> BoomArm;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> CameraComponent;
	
	// Weapon
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Weapon")
	TObjectPtr<USpaceInvadersWeapon> Weapon;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	void OnMovementInputReceived(const FInputActionValue& Value);
	void OnShootInputReceived(const FInputActionValue& Value);
};
