// Fill out your copyright notice in the Description page of Project Settings.


#include "GameFramework/Character.h"
#include "AbilityTask_AttackTrace.h"


UAbilityTask_AttackTrace::UAbilityTask_AttackTrace()
{
	bTickingTask = true;
}

void UAbilityTask_AttackTrace::TickTask(float DeltaTime)
{
	if (!IsValid(Player))
	{
		return;
	}
	FVector AttackRangeLocation;
	AttackRangeLocation = Player->GetMesh()->GetSocketLocation(TraceSocketName);

	//공격 판정범위 디버그 그리기
	DrawDebugSphere(GetWorld(), AttackRangeLocation, TraceSocketRadius/2, 8, FColor::Red, false, 1.f, 0U, 1.f);

	//스윕
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetAvatarActor());

	TArray<FHitResult> HitResult;
	GetWorld()->SweepMultiByObjectType(HitResult,
		PreviousLocation,
		AttackRangeLocation,
		FQuat::Identity,
		FCollisionObjectQueryParams(ECC_Pawn),
		FCollisionShape::MakeSphere(TraceSocketRadius),
		QueryParams
	);

	for (const FHitResult& Hit : HitResult)
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			if (!HitActors.Contains(HitActor))
			{
				HitActors.Add(HitActor);
				OnHit.Broadcast(HitActor);

				UE_LOG(LogTemp, Warning, TEXT("HitActor : %s"), *HitActor->GetName());
			}
		}
	}

	PreviousLocation = Player->GetMesh()->GetSocketLocation(TraceSocketName);
}

UAbilityTask_AttackTrace* UAbilityTask_AttackTrace::CreateAttackTrace(UGameplayAbility* OwningAbility, FName SocketName, float Radius)
{
	UAbilityTask_AttackTrace* Task = NewAbilityTask<UAbilityTask_AttackTrace>(OwningAbility);
	Task->TraceSocketName = SocketName;
	Task->TraceSocketRadius = Radius;
	return Task;
}

void UAbilityTask_AttackTrace::Activate()
{
	Player = Cast<ACharacter>(GetAvatarActor());
	if (IsValid(Player))
	{
		PreviousLocation = Player->GetMesh()->GetSocketLocation(TraceSocketName);
	}

}
