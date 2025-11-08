// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputTriggers.h"
#include "EnhancedPlayerInput.h"
#include "DoubleClickTrigger.generated.h"

UCLASS(BlueprintType,meta = (DisplayName = "DoubleClickTrigger"))
class FPSGAMEPLAY_API UDoubleClickTrigger : public UInputTrigger
{
	GENERATED_BODY()
	
protected:
	virtual ETriggerState UpdateState_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue ModifiedValue, float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Config, Category = "Trigger")
	float DoubleClickWindow = 0.25f;

private:
	double LastClickTime = 0.f;

	bool bHasFirstClick = false;
};
