// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Enums/Enums.h"
#include "ALS_CharacterMovementInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UALS_CharacterMovementInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FPSGAMEPLAY_API IALS_CharacterMovementInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Movement")
	void ReceiveEquipedGun(E_Guns EquipedGun);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Movement")
	void ReceiveCurrentGate(E_Gate Gate);
};
