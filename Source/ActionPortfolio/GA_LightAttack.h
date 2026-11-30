// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_LightAttack.generated.h"

/**
 * 
 */
UCLASS()
class ACTIONPORTFOLIO_API UGA_LightAttack : public UGameplayAbility
{
	GENERATED_BODY()

	UGA_LightAttack();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
