// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LockOnComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLockOnChanged, AActor*, OldTarget, AActor*, NewTarget);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ACTIONPORTFOLIO_API ULockOnComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULockOnComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION() void TargetReleased(AActor* Target);
	UFUNCTION() FVector GetLockOnLocation();
	UFUNCTION() AActor* GetLockOnActor();

	UFUNCTION() void ChangeTarget(AActor* NewTarget, bool bPreviousTargetIsBeingDestroyed);
	UFUNCTION() void ToggleLockOn(FVector PlayerPosition);

	AActor* FindLockOnTarget(FVector PawnLocation);
	bool IsLockedOn() const;

	UPROPERTY(BlueprintAssignable) FOnLockOnChanged OnLockOnChanged;

protected:
	UPROPERTY() TWeakObjectPtr<AActor> LockOnActor;
};
