// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AbilityTask_AttackTrace.h"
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

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AttackMontage;

	//몽타주 끝까지 재생 완료시 콜백
	UFUNCTION()
	void OnAttackMontageEnd();

	//몽타주 중간에 끊겼을 시 콜백
	UFUNCTION()
	void OnAttackMontageCancelled();

	//콤보어택
	UFUNCTION()
	void OnComboAttack(FGameplayEventData Payload);
	
	UFUNCTION()
	void OnComboCheck(FGameplayEventData PayLoad);

	double LastInputTime = -1.f;

	UPROPERTY(EditDefaultsOnly)
	int32 ComboIndex = 0;

	UPROPERTY(EditDefaultsOnly)
	float ComboBufferTime = 0.3f;

	//Attack Window
	UFUNCTION()
	void OnAttackWindowBegin(FGameplayEventData PayLoad);

	UFUNCTION()
	void OnAttackWindowEnd(FGameplayEventData PayLoad);

	UFUNCTION()
	void OnAttackHit(AActor* HitActor);

	//AbilityTask_AttackTrace
	UPROPERTY()
	TObjectPtr<UAbilityTask_AttackTrace> AttackTrace;

	//공격판정 크기
	UPROPERTY(EditDefaultsOnly)
	float AttackRadius = 60.f;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GE_GuardDamage;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GE_GroggyDamage;


};
