// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_LightAttack.h"
#include "NativeGameplayTags.h"
#include "CombatGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UGA_LightAttack::UGA_LightAttack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	ActivationBlockedTags.AddTag(Tag_Groggy);


}

void UGA_LightAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	//어빌리티 커밋 실패시
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{	
		UE_LOG(LogTemp, Warning, TEXT("Attack Ability Failed"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Attack!"));

	//어빌리티 활성화 시 공격 몽타주 실행
	UAbilityTask_PlayMontageAndWait* Task =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);

	//공격 몽타주의 각 조건마다 콜백함수 연결
	Task->OnCompleted.AddDynamic(this, &UGA_LightAttack::OnAttackMontageEnd);
	Task->OnCancelled.AddDynamic(this, &UGA_LightAttack::OnAttackMontageCancelled);
	Task->OnInterrupted.AddDynamic(this, &UGA_LightAttack::OnAttackMontageCancelled);
	Task->ReadyForActivation();
}

void UGA_LightAttack::OnAttackMontageEnd()
{
	UE_LOG(LogTemp, Warning, TEXT("Attack END!"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UGA_LightAttack::OnAttackMontageCancelled()
{
	UE_LOG(LogTemp, Warning, TEXT("Attack CANCELLED!"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
