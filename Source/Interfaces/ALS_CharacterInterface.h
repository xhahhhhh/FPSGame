

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Enums/Enums.h"
#include "ALS_CharacterInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable, BlueprintType)
class UALS_CharacterInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FPSGAMEPLAY_API IALS_CharacterInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterInformation")
	void Get_CurrentState(TEnumAsByte<EMovementMode>& OutPawnMovementMode, E_MovementState& OutMovementState, E_MovementState& OutPreviousMovementState, E_MovementAction& OutMovementAction, E_RotationMode& OutRotationMode, E_Gate& OutActualGate, E_Stance& OutActualStance, EViewMode& OutViewMode, E_OverlayState& OutOverlayState);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterInformation")
	void Get_EssentialValues(FVector& OutVelocity, FVector& OutAcceleration, FVector& OutMovementInput, bool& OutIsMoving, bool& OutHasMovementInput, float& OutSpeed, float& OutMovementInputAmount, FRotator& OutAimingRotation, float& OutAimYawRate);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterInformation")
	void Get_BoolValues(bool& OutIsMoving,bool& OutIsRunning,bool& OutIsSliding,bool& OutIsAiming,bool& OutIsReloading);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_MovementState(E_MovementState NewMovementState);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_MovementAction(E_MovementAction NewMovementAction);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_RotationMode(E_RotationMode NewRotationMode);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_Gate(E_Gate NewGate);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_ViewMode(EViewMode NewViewMode);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterState")
	void Set_OverlayState(E_OverlayState NewOverlayState);

};
