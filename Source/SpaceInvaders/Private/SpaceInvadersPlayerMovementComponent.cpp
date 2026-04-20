// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/SpaceInvadersPlayerMovementComponent.h"


// Sets default values for this component's properties
USpaceInvadersPlayerMovementComponent::USpaceInvadersPlayerMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	MaxSpeed = 600.f;
	Acceleration = 2048.f;
	Deceleration = 2048.f;
}


// Called when the game starts
void USpaceInvadersPlayerMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	
}


// Called every frame
void USpaceInvadersPlayerMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

