// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifyState_AttackWindow.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "CombatGameplayTags.h"

void UAnimNotifyState_AttackWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor != nullptr)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, Event_AttackWindow_Begin, FGameplayEventData());
	}
}

void UAnimNotifyState_AttackWindow::NotifyEnd(USkeletalMeshComponent * MeshComp, UAnimSequenceBase * Animation, const FAnimNotifyEventReference & EventReference)
{
	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor != nullptr)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, Event_AttackWindow_End, FGameplayEventData());
	}
}
