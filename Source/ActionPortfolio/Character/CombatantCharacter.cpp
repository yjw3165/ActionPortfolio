// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatantCharacter.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GAS/CombatGameplayTags.h"
#include "LockOn/LockOnComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "InputActionValue.h"

// Sets default values
ACombatantCharacter::ACombatantCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	CombatAttributeSet = CreateDefaultSubobject<UCombatAttributeSet>(TEXT("CombatAttributeSet"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
}

// Called when the game starts or when spawned
void ACombatantCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	ASC->InitAbilityActorInfo(this, this);
	ASC->GiveAbility(GA_LightAttack);

	CombatComponent->OnGroggyChangedDelegate.AddDynamic(this, &ACombatantCharacter::OnGroggy);
}

void ACombatantCharacter::OnAttack()
{
	if (!ASC->TryActivateAbilityByClass(GA_LightAttack))
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Event_Attack_Input, FGameplayEventData());
	}
}

void ACombatantCharacter::OnGroggy(bool bIsGroggy)
{

}

UAbilitySystemComponent* ACombatantCharacter::GetAbilitySystemComponent() const
{
	return ASC.Get();
}
