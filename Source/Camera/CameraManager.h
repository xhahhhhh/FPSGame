// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CameraAnimInstance.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/SkeletalMeshComponent.h"
#include "CameraManager.generated.h"

/**
 * 
 */
UCLASS()
class FPSGAMEPLAY_API ACameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
public:
	ACameraManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	USkeletalMeshComponent* CameraBehavier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ControlledPawn")
	TObjectPtr<APawn> ControlledPawn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraRotation")
	FRotator TargetCameraRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraRotation")
	FRotator DebugViewRotation{ -5.f, 180.f, 0.f };

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraRotation")
	FTransform SmoothTargetPivot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraLocation")
	FVector PivotLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraLocation")
	FVector DebugViewOffset{350.f,0.f,50.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "CameraLocation")
	FVector TargetCameraLocation;

	UFUNCTION(BlueprintCallable)
	void OnPosses(APawn* OnePawn);


};
