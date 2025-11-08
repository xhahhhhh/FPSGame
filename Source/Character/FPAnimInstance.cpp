// Fill out your copyright notice in the Description page of Project Settings.


#include "FPAnimInstance.h"

void UFPAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	GetBaseParams();

	ClampedVelocity = ClampVelocity(Velocity);
}

void UFPAnimInstance::GetBaseParams()
{
	APawn* OwningPawn = TryGetPawnOwner();

	if (OwningPawn && OwningPawn->Implements<UALS_CharacterInterface>())
	{
		if (!CharacterInterface || CharacterInterface.GetObject() != OwningPawn)
		{
			CharacterInterface = TScriptInterface<IALS_CharacterInterface>(OwningPawn);
		}
		if (CharacterInterface)
		{
			CharacterInterface->Execute_Get_EssentialValues(OwningPawn, Velocity, Acceleration, MovementInput, IsMoving, HasMovementInput, Speed, MovementInputAmount, AimingRotation, AimYawRate);
			CharacterInterface->Execute_Get_BoolValues(OwningPawn, bIsMoving, bIsRunning, bIsSliding, bIsAiming, bIsReloading);
		}
	}
}

FVector UFPAnimInstance::ClampVelocity(FVector& InVelocity)
{
	return FVector(
		FMath::Clamp(InVelocity.X, -1.f, 1.f),
		FMath::Clamp(InVelocity.Y, -1.f, 1.f),
		FMath::Clamp(InVelocity.Z, -1.f, 1.f)
	);
}
