// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ALS_CameraInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UALS_CameraInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class FPSGAMEPLAY_API IALS_CameraInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category = "Camera System")
	void Get_CameraParameters(double& TP_FOV, double& FP_FOV, bool& RightShoulder);

	UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category = "Camera System")
	FVector Get_FP_CameraTarget();

	UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category = "Camera System")
	FTransform Get_3P_PivotTarget();

	UFUNCTION(BlueprintNativeEvent,BlueprintCallable,Category = "Camera System")
	void Get_3P_TraceParams(FVector& TraceOrigin, double& TraceRadius, TEnumAsByte<ETraceTypeQuery>& TraceChannel);

};
