// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_LightAttack.h"
#include "NativeGameplayTags.h"
#include "CombatGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Anim/AnimNotifyState_AttackWindow.h"
#include "GameFramework/Character.h"

UGA_LightAttack::UGA_LightAttack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	ActivationBlockedTags.AddTag(Tag_Groggy);
	ActivationOwnedTags.AddTag(Tag_Attacking);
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

	//콤보 체크하기위한 인풋체크 변수 LastInputTime 초기화
	LastInputTime = -1.f;
	ComboIndex = 1;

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

	//추가 인풋 대기 태스크
	UAbilityTask_WaitGameplayEvent* AttackInputWaitEventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_Attack_Input, nullptr, false, true);
	if (AttackInputWaitEventTask)
	{
		AttackInputWaitEventTask->EventReceived.AddDynamic(this, &UGA_LightAttack::OnComboAttack);
		AttackInputWaitEventTask->ReadyForActivation();
	}

	//콤보 입력 대기 태스크
	UAbilityTask_WaitGameplayEvent* ComboCheckWaitEventTast =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_Combo_Check, nullptr, false, true);
	if (ComboCheckWaitEventTast)
	{
		ComboCheckWaitEventTast->EventReceived.AddDynamic(this, &UGA_LightAttack::OnComboCheck);
		ComboCheckWaitEventTast->ReadyForActivation();
	}

	//공격판정 시작이벤트 대기 태스크
	UAbilityTask_WaitGameplayEvent* AttackWindowBeingWaitEvent =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_AttackWindow_Begin, nullptr, false, true);
	if (AttackWindowBeingWaitEvent)
	{
		AttackWindowBeingWaitEvent->EventReceived.AddDynamic(this, &UGA_LightAttack::OnAttackWindowBegin);
		AttackWindowBeingWaitEvent->ReadyForActivation();
	}

	//공격판정 끝이벤트 대기 태스크
	UAbilityTask_WaitGameplayEvent* AttackWindowEndWaitEvent =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_AttackWindow_End, nullptr, false, true);
	if (AttackWindowEndWaitEvent)
	{
		AttackWindowEndWaitEvent->EventReceived.AddDynamic(this, &UGA_LightAttack::OnAttackWindowEnd);
		AttackWindowEndWaitEvent->ReadyForActivation();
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

void UGA_LightAttack::OnComboAttack(FGameplayEventData Payload)
{
	LastInputTime = GetWorld()->GetTimeSeconds();
	UE_LOG(LogTemp, Warning, TEXT("Combo Input time : %f"), LastInputTime);
}

void UGA_LightAttack::OnComboCheck(FGameplayEventData PayLoad)
{
	float time = GetWorld()->GetTimeSeconds() - LastInputTime;
	
	if (time <= ComboBufferTime)
	{
		//다음 콤보
		ComboIndex = ComboIndex + 1;
		FName SectionName(*FString::Printf(TEXT("Attack%02d"), ComboIndex));

		//입력 타이밍 로그
		//UE_LOG(LogTemp, Warning, TEXT("Time : %f , SectionName : %s"), time, *SectionName.ToString());

		//다음 콤보 섹션으로 이동
		MontageJumpToSection(SectionName);

		//
		LastInputTime = -1.f;
	}
}

void UGA_LightAttack::OnAttackWindowBegin(FGameplayEventData PayLoad)
{
	FName AttackSocketName;
	const UAnimNotifyState_AttackWindow* Window = 
		Cast<UAnimNotifyState_AttackWindow>(PayLoad.OptionalObject);

	if (Window)
	{
		AttackSocketName = Window->SocketName;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WARNING :: Attack Socket Name is NULL"));
	}

	if (IsValid(AttackTrace = UAbilityTask_AttackTrace::CreateAttackTrace(this, AttackSocketName, AttackRadius)))
	{
		AttackTrace->OnHit.AddDynamic(this, &UGA_LightAttack::OnAttackHit);
		AttackTrace->ReadyForActivation();
	}
}

void UGA_LightAttack::OnAttackWindowEnd(FGameplayEventData PayLoad)
{
	if (IsValid(AttackTrace))
	{
		AttackTrace->EndTask();
		AttackTrace = nullptr;
	}
}

void UGA_LightAttack::OnAttackHit(AActor* HitActor)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (ASC == nullptr)
	{
		//ASC 없음
		return;
	}

	//일반 공격
	FGameplayEffectContextHandle NormalAttackContext = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle NormalAttackSpec = ASC->MakeOutgoingSpec(GE_GuardDamage, 1.f, NormalAttackContext);

	//그로기 상태 공격
	FGameplayEffectContextHandle GroggyAttackContext = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle GroggyAttackSpec = ASC->MakeOutgoingSpec(GE_GroggyDamage, 1.f, GroggyAttackContext);
	
	UAbilitySystemComponent* HitActorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);

	if (HitActorASC != nullptr)
	{
		//빈 태그 컨테이너 선언
		FGameplayTagContainer FindTagContainer;
		//찾을 태그 추가
		FindTagContainer.AddTag(Tag_Team);

		//액터의 태그 전부 태그 컨테이너에 복사
		FindTagContainer = ASC->GetOwnedGameplayTags().Filter(FindTagContainer);

		if (HitActorASC->HasAnyMatchingGameplayTags(FindTagContainer))
		{
			return;
		}

		if (HitActorASC->HasMatchingGameplayTag(Tag_Groggy))
		{
			if (GroggyAttackSpec.IsValid())
			{
				ASC->ApplyGameplayEffectSpecToTarget(*GroggyAttackSpec.Data.Get(), HitActorASC);
				UE_LOG(LogTemp, Warning, TEXT("Groggy Attack : Hit Actor : %s"), *HitActor->GetName());
			}
		}
		else
		{
			if (NormalAttackSpec.IsValid())
			{
				ASC->ApplyGameplayEffectSpecToTarget(*NormalAttackSpec.Data.Get(), HitActorASC);
				UE_LOG(LogTemp, Warning, TEXT("Normal Attack : Hit Actor : %s"), *HitActor->GetName());
			}
		}
	}
}
