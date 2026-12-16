// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"

AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	LockOnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("LockOnPoint"));
	LockOnPoint->SetupAttachment(RootComponent);
	LockOnPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LockOnPointMesh"));
	LockOnPointMesh->SetupAttachment(LockOnPoint);
	LockOnPointMesh->SetVisibility(false);
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEnemyCharacter::Tick(float DeltaTime)
{

	//Debugging HP / Posture Value
	FString DebugText = FString::Printf(TEXT("HP : %.0f \n Posture : %.0f"), CombatAttributeSet->GetHealth(), CombatAttributeSet->GetPosture());
	FVector ComponentLocation = LockOnPointMesh->GetComponentLocation();
	FVector DebutTextLocation = FVector(ComponentLocation.X, ComponentLocation.Y, ComponentLocation.Z + 60);
	DrawDebugString(GetWorld(), DebutTextLocation, DebugText, nullptr, FColor::Red, 0.0f, true, 1.5f);
}

void AEnemyCharacter::OnGroggy(bool bIsGroggy)
{
	if (bIsGroggy)
	{
		GetMesh()->SetMaterial(0, GroggyMaterial);
	}
	else
	{
		GetMesh()->SetMaterial(0, DefaultMaterial);
	}
}

void AEnemyCharacter::OnLockedOn_Implementation()
{
	LockOnPointMesh->SetVisibility(true);
}

void AEnemyCharacter::OnLockReleased_Implementation()
{
	LockOnPointMesh->SetVisibility(false);
}

FVector AEnemyCharacter::GetLockOnPointLocation_Implementation() const
{
	return LockOnPoint->GetComponentLocation();
}
