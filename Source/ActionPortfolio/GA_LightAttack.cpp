// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_LightAttack.h"
#include "NativeGameplayTags.h"
#include "CombatGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"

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
	UAbilityTask_PlayMontageAndWait* PlayMontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, AttackMontage);

	//공격 몽타주의 각 조건마다 콜백함수 연결 , 활성화 준비
	if (PlayMontageTask)
	{
		PlayMontageTask->OnCompleted.AddDynamic(this, &UGA_LightAttack::OnAttackMontageEnd);
		PlayMontageTask->OnCancelled.AddDynamic(this, &UGA_LightAttack::OnAttackMontageCancelled);
		PlayMontageTask->OnInterrupted.AddDynamic(this, &UGA_LightAttack::OnAttackMontageCancelled);
		PlayMontageTask->ReadyForActivation();
	}

	//지정된 태그가 발생할 때 까지 기다리는 태스크
	UAbilityTask_WaitGameplayEvent* WaitEventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_Attack_Hit, nullptr, false, true);
	if (WaitEventTask)
	{
		//지정된 태그 수신되면 발동될 콜백함수 연결
		WaitEventTask->EventReceived.AddDynamic(this, &UGA_LightAttack::OnAttackHit);
		//활성화 준비
		WaitEventTask->ReadyForActivation();
	}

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

void UGA_LightAttack::OnAttackHit(FGameplayEventData Playload)
{
	UE_LOG(LogTemp, Warning, TEXT("OnAttackHit"));

	AActor* AttackActor = GetAvatarActorFromActorInfo();
	if (AttackActor == nullptr)
	{
		//AttackActor 정보 없음
		return;
	}


	FVector Start = AttackActor->GetActorLocation();
	FVector End = Start + AttackActor->GetActorForwardVector() * AttackRange;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(AttackActor);

	TArray<FHitResult> HitResult;
	GetWorld()->SweepMultiByObjectType(HitResult,
		Start,
		End,
		FQuat::Identity,
		FCollisionObjectQueryParams(ECC_Pawn),
		FCollisionShape::MakeSphere(AttackRadius),
		QueryParams
	);

	//디버깅 스피어 활성화
	DrawDebugSphere(GetWorld(), End, AttackRadius, 8, FColor::Red, false, 1.f, 0U, 1.f);

	TSet<AActor*> HitActors;

	for (const FHitResult& Hit : HitResult)
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			HitActors.Add(HitActor);
		}
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC == nullptr)
	{
		//ASC 없음
		return;
	}

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(GE_GuardDamage, 1.f, Context);
	if (Spec.IsValid())
	{
		for (AActor* HitActor : HitActors)
		{
			UAbilitySystemComponent* HitActorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);
			if (HitActorASC != nullptr)
			{
				ASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), HitActorASC);
				UE_LOG(LogTemp, Warning, TEXT("Hit Actor : %s"), *HitActor->GetName());
			}
		}
	}
}
