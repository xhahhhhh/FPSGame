// Fill out your copyright notice in the Description page of Project Settings.


#include "RoleAttributesComponent.h"
#include "GameFramework/Actor.h"

URoleAttributesComponent::URoleAttributesComponent()
{

	PrimaryComponentTick.bCanEverTick = true;


}


void URoleAttributesComponent::BeginPlay()
{
	Super::BeginPlay();

	
}



void URoleAttributesComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

bool URoleAttributesComponent::ApplyHealthChange(AActor* InstigatorActor, float DeltaValue)
{
	if(IsDead) return false;

	float ActualDeltaValue = Attributes.Health.ApplyChange(DeltaValue);

	if (ActualDeltaValue != 0.f)
	{
		OnHealthChanged.Broadcast(InstigatorActor,this,Attributes.Health.CurrentValue,ActualDeltaValue);
	}

	if (Attributes.Health.IsEmpty() && !IsDead)
	{
		IsDead = true;
		OnHealthDepleted.Broadcast(InstigatorActor, this);
	}

	return ActualDeltaValue != 0.f;
}

bool URoleAttributesComponent::ApplyStrengthChange(AActor* InstigatorActor, float DeltaValue)
{
	float ActualDeltaValue = Attributes.Strength.ApplyChange(DeltaValue);

	if (ActualDeltaValue != 0.f)
	{
		OnStrengthChanged.Broadcast(InstigatorActor, this, Attributes.Strength.CurrentValue, ActualDeltaValue);
	}
	return ActualDeltaValue != 0.f;
}

bool URoleAttributesComponent::ApplyChargeChange(AActor* InstigatorActor, float DeltaValue)
{
	float ActualDeltaValue = Attributes.Charge.ApplyChange(DeltaValue);

	if (ActualDeltaValue != 0.f)
	{
		OnChargeChanged.Broadcast(InstigatorActor, this, Attributes.Charge.CurrentValue, ActualDeltaValue);
	}
	return ActualDeltaValue != 0.f;
}

bool URoleAttributesComponent::IsAlive() const
{
	return !IsDead;
}

float URoleAttributesComponent::GetHealthPercent() const
{
	return Attributes.Health.GetValuePercent();
}

float URoleAttributesComponent::GetStrengthPercent() const
{
	return Attributes.Strength.GetValuePercent();
}

float URoleAttributesComponent::GetChargePercent() const
{
	return Attributes.Charge.GetValuePercent();
}

void URoleAttributesComponent::SetAttributes(const FCharacterAttributes& NewAttributes)
{
	Attributes = NewAttributes;

	OnHealthChanged.Broadcast(nullptr, this, Attributes.Health.CurrentValue, 0.0f);
	OnStrengthChanged.Broadcast(nullptr, this, Attributes.Health.CurrentValue, 0.0f);
	OnChargeChanged.Broadcast(nullptr, this, Attributes.Health.CurrentValue, 0.0f);
	OnHealthChanged.Broadcast(nullptr, this, Attributes.Health.CurrentValue, 0.0f);
}

