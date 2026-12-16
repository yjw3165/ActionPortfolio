// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GAS/CombatAttributeSet.h"
#include "GAS/CombatComponent.h"
#include "CombatantCharacter.generated.h"

class UInputAction;

UCLASS()
class ACTIONPORTFOLIO_API ACombatantCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:

	/** Constructor */
	ACombatantCharacter();
	virtual void BeginPlay() override;

	/* GAS TEST */
protected:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCombatComponent> CombatComponent;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> ASC;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCombatAttributeSet> CombatAttributeSet;
	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayEffect> GE_GuardDamage;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UGameplayAbility> GA_LightAttack;

	UFUNCTION()
	void OnAttack();

	UFUNCTION()
	virtual void OnGroggy(bool bIsGroggy);

public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
};
