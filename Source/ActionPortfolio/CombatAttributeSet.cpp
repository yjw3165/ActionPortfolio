// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatAttributeSet.h"
#include "GameplayEffectExtension.h"

UCombatAttributeSet::UCombatAttributeSet()
{
	InitGuardGauge(100.f);
	InitMaxGuardGauge(100.f);
}

void UCombatAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	if (Data.EvaluatedData.Attribute == GetGuardGaugeAttribute())
	{
		SetGuardGauge(FMath::Clamp(GetGuardGauge(), 0.f, GetMaxGuardGauge()));
	}
}
