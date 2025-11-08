// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "GameMode/FPSPlayerController.h"
#include "CameraAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class FPSGAMEPLAY_API UCameraAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<APlayerController> PlayerController;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<APawn> ControlledPawn;
};
