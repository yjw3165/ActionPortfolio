// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"
#include "CombatGameplayTags.h"

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	IAbilitySystemInterface* OwnerASC = Cast<IAbilitySystemInterface>(GetOwner());
	if (OwnerASC!=nullptr)
	{
		ASC = OwnerASC->GetAbilitySystemComponent();
		if (IsValid(ASC))
		{
			ASC->GetGameplayAttributeValueChangeDelegate(UCombatAttributeSet::GetHealthAttribute()).AddUObject(this, &UCombatComponent::OnHealthChanged);
			ASC->GetGameplayAttributeValueChangeDelegate(UCombatAttributeSet::GetPostureAttribute()).AddUObject(this, &UCombatComponent::OnPostureChanged);
			ASC->RegisterGameplayTagEvent(Tag_Groggy).AddUObject(this, &UCombatComponent::OnGroggyChanged);
		}
	}
}

void UCombatComponent::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	UE_LOG(LogTemp, Warning, TEXT("HP : %f"), Data.NewValue);
	if (Data.OldValue > 0 && Data.NewValue <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("DEAD"));
	}
}

void UCombatComponent::OnPostureChanged(const FOnAttributeChangeData & Data)
{	
	
	if (Data.OldValue < ASC->GetNumericAttribute(UCombatAttributeSet::GetMaxPostureAttribute()) && Data.NewValue >= ASC->GetNumericAttribute(UCombatAttributeSet::GetMaxPostureAttribute()))
	{
		FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(GE_Groggy, 1.f, Context);

		if (Spec.IsValid())
		{
			ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
			return;
		}
	}
}

void UCombatComponent::OnGroggyChanged(const FGameplayTag Tag, int32 NewCount)
{
	
	UE_LOG(LogTemp, Warning, TEXT("%s : %s , %d"), *GetOwner()->GetName(), *Tag.ToString(), NewCount);
	if (NewCount == 0)
	{
		ASC->SetNumericAttributeBase(UCombatAttributeSet::GetPostureAttribute(), 0.f);
		OnGroggyChangedDelegate.Broadcast(false);

		return;
	}
	OnGroggyChangedDelegate.Broadcast(true);
}

