// Fill out your copyright notice in the Description page of Project Settings.


#include "LockOnTestActor.h"

// Sets default values
ALockOnTestActor::ALockOnTestActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//씬 추가.
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->SetupAttachment(SceneRoot);

	LockOnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("LockOnPoint"));
	LockOnPoint->SetupAttachment(SceneRoot);
	LockOnPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LockOnPointMesh"));
	LockOnPointMesh->SetupAttachment(LockOnPoint);
	LockOnPointMesh->SetVisibility(false);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DefaultMaterialAsset(TEXT("/Engine/MapTemplates/Materials/BasicAsset01.BasicAsset01"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GroggyMaterialAsset(TEXT("/Engine/MapTemplates/Materials/BasicAsset04.BasicAsset04"));

	if (DefaultMaterialAsset.Succeeded())
	{
		UE_LOG(LogTemp, Warning, TEXT("Success to Load Default Material"));
		DefaultMaterial = DefaultMaterialAsset.Object;
		SkeletalMeshComponent->SetMaterial(0, DefaultMaterialAsset.Object);
	}

	if (GroggyMaterialAsset.Succeeded())
	{
		UE_LOG(LogTemp, Warning, TEXT("Success to Load Default Material"));
		GroggyMaterial = GroggyMaterialAsset.Object;
	}

	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	CombatAttributeSet = CreateDefaultSubobject<UCombatAttributeSet>(TEXT("CombatAttributeSet"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
}

// Called when the game starts or when spawned
void ALockOnTestActor::BeginPlay()
{
	Super::BeginPlay();
	
	ASC->InitAbilityActorInfo(this, this);
	CombatComponent->OnGroggyChangedDelegate.AddDynamic(this, &ALockOnTestActor::OnGroggy);
}

// Called every frame
void ALockOnTestActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ALockOnTestActor::OnLockedOn_Implementation()
{
	LockOnPointMesh->SetVisibility(true);
}

void ALockOnTestActor::OnLockReleased_Implementation()
{
	LockOnPointMesh->SetVisibility(false);
}

FVector ALockOnTestActor::GetLockOnPointLocation_Implementation() const
{
	return LockOnPoint->GetComponentLocation();
}

UAbilitySystemComponent* ALockOnTestActor::GetAbilitySystemComponent() const
{
	return ASC.Get();
}

void ALockOnTestActor::OnGroggy(bool bisGroggy)
{
	if (bisGroggy)
	{
		SkeletalMeshComponent->SetMaterial(0, GroggyMaterial);
	}
	else
	{
		SkeletalMeshComponent->SetMaterial(0, DefaultMaterial);
	}
}

