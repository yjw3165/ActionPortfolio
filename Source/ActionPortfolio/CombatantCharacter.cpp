// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatantCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "CombatGameplayTags.h"
#include "LockOnComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "InputActionValue.h"

// Sets default values
ACombatantCharacter::ACombatantCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	CombatAttributeSet = CreateDefaultSubobject<UCombatAttributeSet>(TEXT("CombatAttributeSet"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
}

// Called when the game starts or when spawned
void ACombatantCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACombatantCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACombatantCharacter::OnAttack()
{
	if (!ASC->TryActivateAbilityByClass(GA_LightAttack))
	{
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, Event_Attack_Input, FGameplayEventData());
	}
}

void ACombatantCharacter::TestGuardDamage()
{
	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(GE_GuardDamage, 1.f, Context);
	if (Spec.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Execute TestGuardDamage"));
		ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		return;
	}
}

void ACombatantCharacter::TestEnemyDamage()
{
	ULockOnComponent* TargetLockOnComponent = GetController()->GetComponentByClass<ULockOnComponent>();
	if (TargetLockOnComponent != nullptr)
	{
		AActor* TargetActor = TargetLockOnComponent->GetLockOnActor();
		if (TargetActor != nullptr)
		{
			UAbilitySystemComponent* TargetASC = TargetActor->GetComponentByClass<UAbilitySystemComponent>();
			if (TargetASC != nullptr)
			{
				FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
				FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(GE_GuardDamage, 1.f, Context);
				ASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);
			}
		}
	}
}

UAbilitySystemComponent* ACombatantCharacter::GetAbilitySystemComponent() const
{
	return ASC.Get();
}
