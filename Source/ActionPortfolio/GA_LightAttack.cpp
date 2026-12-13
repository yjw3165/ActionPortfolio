// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_LightAttack.h"
#include "NativeGameplayTags.h"
#include "CombatGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AnimNotifyState_AttackWindow.h"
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

	//지정된 태그가 발생할 때 까지 기다리는 태스크
	UAbilityTask_WaitGameplayEvent* WaitEventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, Event_Attack_Hit, nullptr, false, true);
	if (WaitEventTask)
	{
		//지정된 태그 수신되면 발동될 콜백함수 연결
		//WaitEventTask->EventReceived.AddDynamic(this, &UGA_LightAttack::OnAttackHit);
		//활성화 준비
		WaitEventTask->ReadyForActivation	();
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

void UGA_LightAttack::OnAttackHit(FGameplayEventData Payload)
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

	//일반 공격
	FGameplayEffectContextHandle NormalAttackContext = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle NormalAttackSpec = ASC->MakeOutgoingSpec(GE_GuardDamage, 1.f, NormalAttackContext);

	//그로기 상태 공격
	FGameplayEffectContextHandle GroggyAttackContext = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle GroggyAttackSpec = ASC->MakeOutgoingSpec(GE_GroggyDamage, 1.f, GroggyAttackContext);

	for (AActor* HitActor : HitActors)
	{
		UAbilitySystemComponent* HitActorASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(HitActor);
		if (HitActorASC != nullptr)
		{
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
		UE_LOG(LogTemp, Warning, TEXT("Time : %f , SectionName : %s"), time, *SectionName.ToString());

		//다음 콤보 섹션으로 이동
		MontageJumpToSection(SectionName);

		//
		LastInputTime = -1.f;
	}
}

void UGA_LightAttack::OnAttackWindowBegin(FGameplayEventData PayLoad)
{
	UE_LOG(LogTemp, Warning, TEXT("Attack Window Begin"));
	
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

	if (IsValid(AbilityTask_AttackTrace = UAbilityTask_AttackTrace::CreateAttackTrace(this, AttackSocketName, AttackRadius)))
	{
		AbilityTask_AttackTrace->OnHit.AddDynamic(this, &UGA_LightAttack::OnApplyAttackEffect);
		AbilityTask_AttackTrace->ReadyForActivation();
	}
}

void UGA_LightAttack::OnAttackWindowEnd(FGameplayEventData PayLoad)
{
	UE_LOG(LogTemp, Warning, TEXT("Attack Window End"));
	if (IsValid(AbilityTask_AttackTrace))
	{
		AbilityTask_AttackTrace->EndTask();
		AbilityTask_AttackTrace = nullptr;
	}
}

void UGA_LightAttack::OnApplyAttackEffect(AActor* HitActor)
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
