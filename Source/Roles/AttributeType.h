#pragma once

#include "CoreMinimal.h"
#include "AttributeType.generated.h"

USTRUCT(BlueprintType)
struct FBaseAttribute
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	FName AttributeName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float BaseValue;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float CurrentValue;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxValue;
	FBaseAttribute()
		: AttributeName(NAME_None), BaseValue(0.0f), CurrentValue(0.0f), MaxValue(0.0f)
	{}

	float ApplyChange(float DeltaValue)
	{
		float OldValue = CurrentValue;
		CurrentValue = FMath::Clamp(CurrentValue + DeltaValue, 0.0f, MaxValue);
		return CurrentValue - OldValue;
	}

	float GetValuePercent() const
	{
		return MaxValue > 0.0f ? CurrentValue / MaxValue : 0.0f;
	}

	bool IsEmpty() const
	{
		return CurrentValue <= 0.0f;
	}

	bool IsFull() const
	{
		return CurrentValue >= MaxValue;
	}
};

USTRUCT(BlueprintType)
struct FCharacterAttributes
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	FBaseAttribute Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	FBaseAttribute Strength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	FBaseAttribute Charge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	FBaseAttribute Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	int32 Level;

	//FCharacterAttributes()
	//	: Level(1)
	//{
	//	Health = FBaseAttribute(Health,100.f,100.f,100.f);
	//	Strength = FBaseAttribute(Strength,100.f,100.f,100.f);
	//	Charge = FBaseAttribute(Charge,100.f,100.f,100.f);
	//	Speed = FBaseAttribute(Speed,350.f,350.f,350.f);
	//}
};