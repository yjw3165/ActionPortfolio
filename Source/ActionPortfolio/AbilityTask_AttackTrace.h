// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_AttackTrace.generated.h"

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

	static UAbilityTask_AttackTrace* CreateAttackTrace(UGameplayAbility* OwningAbility, FName SocketName, float Radius);
};
