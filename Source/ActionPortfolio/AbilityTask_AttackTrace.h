// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_AttackTrace.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAttackTraceHitDelegate, AActor*, HitActor);
/**
 * 
 */
UCLASS()
class ACTIONPORTFOLIO_API UAbilityTask_AttackTrace : public UAbilityTask
{
public:
	GENERATED_BODY()
	UAbilityTask_AttackTrace();

	void TickTask(float DeltaTime) override;

	FName TraceSocketName;
	float TraceSocketRadius;
	FVector PreviousLocation;

	UPROPERTY()
	FAttackTraceHitDelegate OnHit;

	UPROPERTY()
	TSet<TObjectPtr<AActor>> HitActors;

	UPROPERTY()
	TObjectPtr<ACharacter> Player;


	//
	static UAbilityTask_AttackTrace* CreateAttackTrace(UGameplayAbility* OwningAbility, FName SocketName, float Radius);
	virtual void Activate() override;
};
