// Fill out your copyright notice in the Description page of Project Settings.


#include "DoubleClickTrigger.h"

ETriggerState UDoubleClickTrigger::UpdateState_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue ModifiedValue, float DeltaTime)
{
	if (!ModifiedValue.GetMagnitude())
	{
		return ETriggerState::None;
	}

	const double CurrentTime = PlayerInput->GetOuterAPlayerController()->GetWorld()->GetTimeSeconds();

    if (!bHasFirstClick)
    {
        bHasFirstClick = true;
        LastClickTime = CurrentTime;
        return ETriggerState::None;
    }

    if (CurrentTime - LastClickTime < DoubleClickWindow)
    {
        bHasFirstClick = false;
        LastClickTime = 0.0;
        return ETriggerState::Triggered;
    }

    LastClickTime = CurrentTime;
    return ETriggerState::None;

}
