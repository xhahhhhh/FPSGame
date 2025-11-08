

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Math/Vector.h"
#include "Logging/LogMacros.h"
#include "Engine/DataTable.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Enums/Enums.h"
#include "Macros/CharacterMacros.h"
#include "Sturcts/FPSStruct.h"
#include "FPSAnimInstance.h"


//#define FunctionInit()\
//	{\
//		CreateMacroFunction(ML_IsDifferent,bool,(const auto& A,const auto& B),A==B);\
//	}\

#include "Interfaces/ALS_CameraInterface.h"
#include "Interfaces/ALS_CharacterMovementInterface.h"
#include "Interfaces/ALS_CharacterInterface.h"


#include "FPSCharacterTemplate.generated.h"
using namespace CharacterMacros;
UCLASS()
class FPSGAMEPLAY_API AFPSCharacterTemplate : public ACharacter, public IALS_CameraInterface, public IALS_CharacterMovementInterface, public IALS_CharacterInterface
{
	GENERATED_BODY()

public:

	AFPSCharacterTemplate();

	UCharacterMovementComponent* CharacterMovement = GetCharacterMovement();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Move;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Look;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Run;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Jump;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction > IA_Crouch;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Slide;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Shoot;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Aim;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_Reload;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_SwitchWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_ToggleView;

protected:

	virtual void BeginPlay() override;
	virtual void OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode) override;

public:

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	//基本组件以及控件

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USkeletalMeshComponent* FirstPersonSkeletal;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	//USkeletalMeshComponent* ThirdPersonSkeletal;

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	//UCapsuleComponent* Capsule;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "References")
	UAnimInstance* MainAnimInstance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MovementSystem")
	FDataTableRowHandle MovementModel;

    FMovementSettings_State* MovementDate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MovementSystem")
	FMovementSettings CurrentMovementSettings;

		 
	//基本移动控制变量
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	EViewMode CurrentViewMode;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float Speed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "bool")
	bool bCanJump;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "bool")
	bool bIsMoving;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "bool")
	bool bIsRunning;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "bool")
	bool bIsSliding;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "bool")
	bool bHasMoveMentInput;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	FTimerHandle SlideTimeHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float SlideDuration = 0.6f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsAiming;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsReloading;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BaseParms")
	TMap<E_Gate, FGateSetting> GateSettings = {
		{E_Gate::Walking,FGateSetting{200.f,200.f,200.f,1.f,0,true}},
		{E_Gate::Jogging,FGateSetting{350.f,350.f,500.f,1.f,0,true}},
		{E_Gate::Running,FGateSetting{450.f,450.f,800.f,1.f,0,true}},
	};

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement")
	float CapsuleHalfHeightStanding;

	float OriginalCapsuleHalfHeight;

	//接口变量定义 
	//是否越肩
	UPROPERTY(EditAnywhere, Category = "CameraSystem")
	bool IsRightShoulder;

	//第三人称FOV
	UPROPERTY(EditAnywhere, Category = "CameraSystem")
	float ThirdPersonFOV = 90.f;
	//第一人称FOV
	UPROPERTY(EditAnywhere, Category = "CameraSystem")
	float FirstPersonFOV = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	FVector Acceleration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	FVector PreviousVelocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	FRotator LastVelocityRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	float MovementInputAmount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	FRotator LastAccelerationRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	float PreviousAimYaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	float AimYaw;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LocomotionValue")
	FRotator TargetRotation;




	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enums")
	E_MovementState MovementState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enums")
	E_MovementState PrevMovementState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enums")
	E_MovementAction MovementAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enums")
	E_RotationMode RotationMode;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enums")
	E_Guns EquipedGun;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enums")
	E_Gate CurrentGate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enums")
	E_Stance Stance;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enums")
	EViewMode ViewMode;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enums")
	E_OverlayState OverlayState;

	E_Gate DesiredGate = E_Gate::Running;
	E_RotationMode DesiredRotationMode= E_RotationMode::LookingDirection;
	E_Stance DesiredStance = E_Stance::Standing;


	void OnBeginplay();

	void SetMovementModel();

	//切换视角函数
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void ToggleViewMode();

	//设置视角函数
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetViewMode(EViewMode NewViewMode);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	EViewMode GetCurrentViewMode() const { return CurrentViewMode; }


protected:

	//初始化组件
	void SetupCameraComponents();
	//人物移动
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJump();
	void Landed(const FHitResult& Hit) override;
	void ToogleRun();
	void StartCrouch(const FInputActionValue& Value);
	void Slide(const FInputActionValue& Value);
	bool CanSlide() const;
	void StartSlide();
	void StopSlide();
	void StartShoot();
	void StopShoot();
	void StartAim();
	void StopAim();
	void Reloading();
	void SwitchWeapon(const FInputActionValue& Value);
	void ToggleView();

	void OnMovementModeChanged(EMovementMode PrevMovementMode, EMovementMode NewMovementMode, uint8 PrevCustomMode, uint8 NewCustomMode);
	void OnMovementStateChanged(E_MovementState NewMovementState);
	void OnMovementActionChanged(E_MovementAction NewMovementAction);
	void OnRotationModeChanged(E_RotationMode NewRotationMode);
	void OnGateChanged(E_Gate NewGate);
	void OnViewModeChanged(EViewMode NewViewMode);
	void OnOverlayStateChanged(E_OverlayState NewOverlayState);

	void UpdateGate(E_Gate Gate);
	void UpdateCharacterMovement();

	void UpdateGroudnedRotation();

	bool CanUpdateMovingRotation();

	void SmoothCharacterRotation(FRotator Target,float TargetInterpSpeed,float ActorInterpSpeed);

	bool CanRun();

	E_Gate GetAllowedGate();

	E_Gate GetActualGate(E_Gate AllowedGate);

	void UpdateDynamicMovementSettings(E_Gate AllowGate);

	FMovementSettings GetTargetMovementSettings();

	float GetMappedSpeed();

	void SetEssentialValue();

	void CalculateInputRotator();

	void CalculateSpeedRotator();

	float CalculateGroundedRotationRate();

	//计算每帧加速度大小
	FVector CalculateAcceleration();

	//获取上一帧旋转值和速度值
	void CacheValues();

	

public:
	//接口
	virtual void Get_CameraParameters_Implementation(double& TP_FOV, double& FP_FOV, bool& RightShoulder) override;
	virtual FVector Get_FP_CameraTarget_Implementation() override;
	virtual FTransform Get_3P_PivotTarget_Implementation()override;
	virtual void Get_3P_TraceParams_Implementation(FVector& TraceOrigin, double& TraceRadius, TEnumAsByte<ETraceTypeQuery>& TraceChannel) override;
	virtual void Get_CurrentState_Implementation(TEnumAsByte<EMovementMode>& OutPawnMovementMode, E_MovementState& OutMovementState, E_MovementState& OutPreviousMovementState, E_MovementAction& OutMovementAction, E_RotationMode& OutRotationMode, E_Gate& OutActualGate, E_Stance& OutActualStance, EViewMode& OutViewMode, E_OverlayState& OutOverlayState) override;
	virtual void Get_EssentialValues_Implementation(FVector& OutVelocity, FVector& OutAcceleration, FVector& OutMovementInput, bool& OutIsMoving, bool& OutHasMovementInput, float& OutSpeed, float& OutMovementInputAmount, FRotator& OutAimingRotation, float& OutAimYawRate) override;
	virtual void Get_BoolValues_Implementation(bool& OutIsMoving, bool& OutIsRunning, bool& OutIsSliding, bool& OutIsAiming, bool& OutIsReloading) override;


	virtual void Set_MovementState_Implementation(E_MovementState NewMovementState) override;
	virtual void Set_MovementAction_Implementation(E_MovementAction NewMovementAction) override;
	virtual void Set_RotationMode_Implementation(E_RotationMode NewRotationMode) override;
	virtual void Set_Gate_Implementation(E_Gate NewGate) override;
	virtual void Set_ViewMode_Implementation(EViewMode NewViewMode) override;
	virtual void Set_OverlayState_Implementation(E_OverlayState NewOverlayState)override;

	void FixDiagonalGamepadValues(float YIn, float XIn, double& YOut, double& XOut);
public:
	UFUNCTION(BlueprintCallable, Category = "Animation")
	bool IsAiming() const { return bIsAiming; }

	UFUNCTION(BlueprintCallable, Category = "Animation")
	bool IsRunning() const { return bIsRunning; }
};
