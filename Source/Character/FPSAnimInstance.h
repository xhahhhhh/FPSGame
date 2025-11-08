// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Sturcts/FPSStruct.h"
#include "Interfaces/ALS_CharacterMovementInterface.h"
#include "FPSAnimInstance.generated.h"

/**
 * 
 */
class AFPSCharacterTemplate;

UCLASS()
class FPSGAMEPLAY_API UFPSAnimInstance : public UAnimInstance,public IALS_CharacterMovementInterface
{
	GENERATED_BODY()

public:
	UFPSAnimInstance();

    virtual void NativeInitializeAnimation() override;

	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    float Direction; 

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    bool bIsInAir;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    bool bIsAiming; 

    ACharacter* Character;

    float DeltaTimeX;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curves")
    UCurveFloat* DiagonalScaleAmountCurves;


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FVector CharacterVelocity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    float VelocityBlendInterpSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FVector Acceleration;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FVector MovementInput;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    bool bIsMoving;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    bool bHasMovementInput;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    bool bShouldMove;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    float Speed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
    float MovementInputAmount;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FRotator AimingRotation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    float AimYawRate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FVector WorldLocation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    FRotator WorldRotation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Locomotion")
    float VelocityLocomotionAngle;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    TEnumAsByte<EMovementMode> PawnMovementMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_MovementState MovementState;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_MovementState PrevMovementState;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_MovementAction MovementAction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_RotationMode RotationMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_Gate CuttentGate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_Stance ActualStance;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    EViewMode ViewMode;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_OverlayState OverlayState;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_Guns EquipGun;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_LocomotionDirections VelocityLocomotionDirections;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CurrentState")
    E_MovementDirection MovementDirection;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VelocityBlend")
    FVelocityBlend VelocityBlend;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Diagonal")
    float DiagonalScaleAmount;

    FVector RelativeAcceleration;
    FLeanAmount LeanAmount;
    float GroundedLeanInterpSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curves")
    UCurveFloat* StrideBlendNWalk;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curves")
    UCurveFloat* StrideBlendNRun;


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curves")
    UCurveFloat* StrideBlendCWalk;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anim")
    float WalkRunBlend;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anim")
    float StrideBlend;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anim")
    float StandPlayRate;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Anim")
    float CrouchPlayRate;

    float AnimatedWalkSpeed = 175.f;
    float AnimatedJogpeed = 350.f;
    float AnimatedRunpeed = 600.f;
    float AnimatedCrouchpeed = 100.f;

    //UFUNCTION(BlueprintCallable)
    //void GetCharacterMovement();

    //ºê
    float GetAnimCurveClamped(FName Name,float Bias,float ClampMin,float ClampMax);

    UFUNCTION(BlueprintCallable)
    void UpdateCharacterInformation();

    void UpdateMovementValues();

    void UpdateRotationValues();

    E_MovementDirection CalculateMovementDirection();

    float CalculateDiagonalAmount();

    FVector CalculateRelativeAccelerationAmount();


    bool ShouldMoveCheck();

    FVelocityBlend CalculateVelocityBlend();

    FVelocityBlend InterpVelocityBlend(FVelocityBlend Current, FVelocityBlend Target, float DeltaTime, float InterpSpeed);

    FLeanAmount InterpLeanAmount(FLeanAmount Current, FLeanAmount Target, float DeltaTime, float InterpSpeed);

    float CalculateWalkRunBlend();

    float CalculateStrideBlend();

    float CalculateStandingPlayRate();
    float CalculateCrouchingPlayRate();

    virtual void ReceiveEquipedGun_Implementation(E_Guns EquipedGun) override;
  
    virtual void ReceiveCurrentGate_Implementation(E_Gate Gate) override;

};
