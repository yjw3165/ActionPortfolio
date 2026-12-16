// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify_ComboCheck.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GAS/CombatGameplayTags.h"

void UAnimNotify_ComboCheck::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	AActor* OwnerActor = MeshComp->GetOwner();
	if (OwnerActor != nullptr)
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(OwnerActor, Event_Combo_Check, FGameplayEventData());
	}
}
