// Fill out your copyright notice in the Description page of Project Settings.


#include "GameFramework/Character.h"
#include "AbilityTask_AttackTrace.h"


UAbilityTask_AttackTrace::UAbilityTask_AttackTrace()
{
	bTickingTask = true;
}

void UAbilityTask_AttackTrace::TickTask(float DeltaTime)
{
	//공격 판정범위 디버그 그리기
	ACharacter* Player = Cast<ACharacter>(GetAvatarActor());
	if (IsValid(Player))
	{
		FVector AttackRagneLocation = Player->GetMesh()->GetSocketLocation(TraceSocketName);
		DrawDebugSphere(GetWorld(), AttackRagneLocation, TraceSocketRadius, 8, FColor::Green, false, -1.f, 0U, 1.f);
	}
}

UAbilityTask_AttackTrace* UAbilityTask_AttackTrace::CreateAttackTrace(UGameplayAbility* OwningAbility, FName SocketName, float Radius)
{
	UAbilityTask_AttackTrace* Task = NewAbilityTask<UAbilityTask_AttackTrace>(OwningAbility);
	Task->TraceSocketName = SocketName;
	Task->TraceSocketRadius = Radius;
	return Task;
}
