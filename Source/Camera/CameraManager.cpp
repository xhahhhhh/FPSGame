// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraManager.h"

ACameraManager::ACameraManager()
{
	CameraBehavier = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonArms"));
	CameraBehavier->SetupAttachment(RootComponent);
}

void ACameraManager::OnPosses(APawn* OnePawn)
{
	ControlledPawn = OnePawn;
	UCameraAnimInstance* AnimInstance = Cast<UCameraAnimInstance>(CameraBehavier->GetAnimInstance());
	AnimInstance->PlayerController = Cast<AFPSPlayerController>(GetOwningPlayerController());
	AnimInstance->ControlledPawn = ControlledPawn;
}

