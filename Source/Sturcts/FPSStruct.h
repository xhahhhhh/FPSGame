// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveVector.h"
#include "Curves/Curvefloat.h"
#include "Engine/DataTable.h"
#include "FPSStruct.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FGateSetting
{
    GENERATED_BODY()

public:
    FGateSetting()
        :MaxWalkSpeed(200),
        MaxAcceleration(200),
        BrakingDeceleration(200),
        BrakingFrictionFactor(1),
        BrakingFriction(0),
        bUseSeperateBrakingFriction(true)
    {
    }

    FGateSetting(float MaxWalkSpeed,float MaxAcceleration,float BrakingDeceleration,float BrakingFrictionFactor,float BrakingFriction,bool UseSeperateBrakingFriction)
       :MaxWalkSpeed(MaxWalkSpeed),
        MaxAcceleration(MaxAcceleration),
        BrakingDeceleration(BrakingDeceleration),
        BrakingFrictionFactor(BrakingFrictionFactor),
        BrakingFriction(BrakingFriction),
        bUseSeperateBrakingFriction(UseSeperateBrakingFriction)
    { }


    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    float MaxWalkSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    float MaxAcceleration;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    float BrakingDeceleration;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    float BrakingFrictionFactor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    float BrakingFriction;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParam")
    bool bUseSeperateBrakingFriction;
};

USTRUCT(BlueprintType)
struct FALS_ComponentAndFransform
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FCameraSettings
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FCameraSettings_Gate
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FCameraSettings_State
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FDynamicMontageParams
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FLeanAmount
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float LR;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float FB;
};

USTRUCT(BlueprintType)
struct FStride_Asset
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FStride_Params
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FStride_TraceSettings
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FMovementSettings
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float WalkSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float JogSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float RunSpeed;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UCurveVector* MovementCurves;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    UCurveFloat* RotationRateCurves;
};

USTRUCT(BlueprintType)
struct FMovementSettings_Stance
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FMovementSettings Standing;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FMovementSettings Crouching;
};

USTRUCT(BlueprintType)
struct FMovementSettings_State :public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FMovementSettings_Stance VelocityDirection;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FMovementSettings_Stance LookingDirection;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FMovementSettings_Stance Aiming;
};

USTRUCT(BlueprintType)
struct FRotationInPlace_Asset
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FTurnInPlace_Asset
{
    GENERATED_BODY()

public:
};

USTRUCT(BlueprintType)
struct FVelocityBlend
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float F;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float B;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float L;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float R;
};




