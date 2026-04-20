// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersPlayer.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Public/SpaceInvadersPlayerMovementComponent.h"
#include "Public/SpaceInvadersWeapon.h"


class UEnhancedInputLocalPlayerSubsystem;
// Sets default values
ASpaceInvadersPlayer::ASpaceInvadersPlayer()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->SetCollisionProfileName(TEXT("Pawn"));
	
	MovementComponent = CreateDefaultSubobject<USpaceInvadersPlayerMovementComponent>(TEXT("MovementComponent"));
	MovementComponent->UpdatedComponent = RootComponent;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	
	Weapon = CreateDefaultSubobject<USpaceInvadersWeapon>(TEXT("Weapon"));
	
	BoomArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("BoomArm"));
	BoomArm->SetupAttachment(RootComponent);
	BoomArm->TargetArmLength = 400.f;
	BoomArm->SocketOffset = FVector(0.0f, 0.0f, 60.0f);
	BoomArm->bUsePawnControlRotation = false;
	BoomArm->bEnableCameraLag = true;
	BoomArm->CameraLagSpeed = 10.f;
	BoomArm->CameraLagMaxDistance = 100.f;
	
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(BoomArm);
	CameraComponent->bUsePawnControlRotation = false;
}

// Called when the game starts or when spawned
void ASpaceInvadersPlayer::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

// Called every frame
void ASpaceInvadersPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ASpaceInvadersPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveInputAction)
		{
			EnhancedInputComponent->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ASpaceInvadersPlayer::OnMovementInputReceived);
		}

		if (ShootInputAction)
		{
			EnhancedInputComponent->BindAction(ShootInputAction, ETriggerEvent::Started, this, &ASpaceInvadersPlayer::OnShootInputReceived);
			EnhancedInputComponent->BindAction(ShootInputAction, ETriggerEvent::Completed, this, &ASpaceInvadersPlayer::OnShootInputReceived);
		}
	}
}

float ASpaceInvadersPlayer::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.f, MaxHealth);
	
	if (CurrentHealth <= 0.f)
	{
		Destroy();
	}
	
	return ActualDamage;
}

void ASpaceInvadersPlayer::OnMovementInputReceived(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller)
	{
		const FVector UpVector = GetActorUpVector();
		const FVector RightVector = GetActorRightVector();
		AddMovementInput(UpVector, MovementVector.Y);
		AddMovementInput(RightVector, MovementVector.X);
	}
}

void ASpaceInvadersPlayer::OnShootInputReceived(const FInputActionValue& Value)
{
	if (!Weapon) return;
	Weapon->bWantsToShoot = Value.Get<bool>();
}

