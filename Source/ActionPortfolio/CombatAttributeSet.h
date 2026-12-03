// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "CombatAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class ACTIONPORTFOLIO_API UCombatAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UCombatAttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, Health);

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, MaxHealth);

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData Posture;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, Posture);

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	FGameplayAttributeData MaxPosture;
	ATTRIBUTE_ACCESSORS_BASIC(UCombatAttributeSet, MaxPosture);


	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
};
