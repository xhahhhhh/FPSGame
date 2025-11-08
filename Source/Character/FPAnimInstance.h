// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"


#include "Interfaces/ALS_CharacterInterface.h"
#include "FPAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class FPSGAMEPLAY_API UFPAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

private:
	TScriptInterface<IALS_CharacterInterface> CharacterInterface;

public:

	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Base")
	FVector Velocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	FVector ClampedVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	FVector Acceleration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	FVector MovementInput;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool IsMoving;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	bool HasMovementInput;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	float MovementInputAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	FRotator AimingRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Base")
	float AimYawRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool bIsMoving;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool bIsRunning;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool bIsSliding;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool bIsAiming;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "bool")
	bool bIsReloading;

	void GetBaseParams();
	
	FVector ClampVelocity(FVector& InVelocity);
};
