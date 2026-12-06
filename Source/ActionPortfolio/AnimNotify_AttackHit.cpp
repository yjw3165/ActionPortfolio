// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimNotify_AttackHit.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "CombatGameplayTags.h"


void UAnimNotify_AttackHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor != nullptr)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, Event_Attack_Hit,FGameplayEventData());
	}
}
