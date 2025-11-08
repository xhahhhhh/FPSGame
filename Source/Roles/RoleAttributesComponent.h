// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeType.h"
#include "RoleAttributesComponent.generated.h"

//属性委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnAttributeChanged, AActor*, InstigatorActor, URoleAttributesComponent*, OwningComponent, float, NewValue, float, Delta);

//生命值耗尽委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthDepleted, AActor*, InstigatorActor, URoleAttributesComponent*, OwningComponent);

////充能耗尽委托
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnChargeChanged, AActor*, InstigatorActor, URoleAttributesComponent*, OwningComponent);
//
////力量耗尽委托
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStrengthChanged, AActor*, InstigatorActor, URoleAttributesComponent*, OwningComponent);

//升级委托
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLevelUp, int32, NewLevel, URoleAttributesComponent*, OwningComponent);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FPSGAMEPLAY_API URoleAttributesComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	URoleAttributesComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes",SaveGame)
	FCharacterAttributes Attributes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attributes")
	bool IsDead;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	bool ApplyHealthChange(AActor* InstigatorActor, float DeltaValue);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	bool ApplyStrengthChange(AActor* InstigatorActor, float DeltaValue);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	bool ApplyChargeChange(AActor* InstigatorActor, float DeltaValue);

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	bool IsAlive() const;

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	float GetStrengthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	float GetChargePercent() const;

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FORCEINLINE float GetHealth() const { return Attributes.Health.CurrentValue; }

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FORCENOINLINE float GetStrength() const { return Attributes.Strength.CurrentValue; }

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FORCEINLINE float GetCharge() const { return Attributes.Charge.CurrentValue; }

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FORCEINLINE int32 GetLevel() const { return Attributes.Level; }

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	FORCEINLINE FCharacterAttributes GetAttributes() const { return Attributes; }

	UFUNCTION(BlueprintCallable, Category = "Attributes")
	void SetAttributes(const FCharacterAttributes& NewAttributes);

	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged OnStrengthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnAttributeChanged OnChargeChanged;

	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnHealthDepleted OnHealthDepleted;

	UPROPERTY(BlueprintAssignable, Category = "Attributes")
	FOnLevelUp OnLevelUp;
};
