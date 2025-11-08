
#include "FPSCharacterTemplate.h"
#include <iostream>
#include "InputTrigger/DoubleClickTrigger.h"

AFPSCharacterTemplate::AFPSCharacterTemplate()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	CharacterMovement->JumpZVelocity = 600.f;
	CharacterMovement->AirControl = 0.4f;
	CharacterMovement->bOrientRotationToMovement = true;
	bIsRunning = false;
	OriginalCapsuleHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();

	SetupCameraComponents();
}

void AFPSCharacterTemplate::BeginPlay()
{
	Super::BeginPlay();
	OnBeginplay();

	SetViewMode(EViewMode::ThirdPerson);
}

void AFPSCharacterTemplate::OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PrevMovementMode, PreviousCustomMode);

	OnMovementModeChanged(PrevMovementMode, CharacterMovement->MovementMode, PreviousCustomMode, CharacterMovement->CustomMovementMode);

}

void AFPSCharacterTemplate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SetEssentialValue();
	CacheValues();

	switch (MovementState)
	{
	case E_MovementState::None:
		break;
	case E_MovementState::Grounded:
		UpdateCharacterMovement();
		UpdateGroudnedRotation();
		break;
	case E_MovementState::InAir:
		break;
	case E_MovementState::Striding:
		break;
	case E_MovementState::Ragdoll:
		break;
	}
}

void AFPSCharacterTemplate::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AFPSCharacterTemplate::Move);
	EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AFPSCharacterTemplate::Look);
	EnhancedInputComponent->BindAction(IA_Run, ETriggerEvent::Started, this, &AFPSCharacterTemplate::ToogleRun);
	EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Started, this, &AFPSCharacterTemplate::StartJump);
	EnhancedInputComponent->BindAction(IA_Crouch, ETriggerEvent::Triggered, this, &AFPSCharacterTemplate::StartCrouch);
	EnhancedInputComponent->BindAction(IA_Slide, ETriggerEvent::Started, this, &AFPSCharacterTemplate::Slide);
	EnhancedInputComponent->BindAction(IA_Slide, ETriggerEvent::Completed, this, &AFPSCharacterTemplate::StopSlide);
	EnhancedInputComponent->BindAction(IA_Shoot, ETriggerEvent::Started, this, &AFPSCharacterTemplate::StartShoot);
	EnhancedInputComponent->BindAction(IA_Shoot, ETriggerEvent::Completed, this, &AFPSCharacterTemplate::StopShoot);
	EnhancedInputComponent->BindAction(IA_Aim, ETriggerEvent::Started, this, &AFPSCharacterTemplate::StartAim);
	EnhancedInputComponent->BindAction(IA_Aim, ETriggerEvent::Completed, this, &AFPSCharacterTemplate::StopAim);
	EnhancedInputComponent->BindAction(IA_Reload, ETriggerEvent::Started, this, &AFPSCharacterTemplate::Reloading);
	EnhancedInputComponent->BindAction(IA_ToggleView, ETriggerEvent::Started, this, &AFPSCharacterTemplate::ToggleView);
	EnhancedInputComponent->BindAction(IA_SwitchWeapon, ETriggerEvent::Started, this, &AFPSCharacterTemplate::SwitchWeapon);
}

void AFPSCharacterTemplate::SetupCameraComponents()
{

	FirstPersonSkeletal = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonArms"));
	FirstPersonSkeletal->SetupAttachment(RootComponent);
	FirstPersonSkeletal->SetOnlyOwnerSee(true);
	FirstPersonSkeletal->bCastDynamicShadow = false;
	FirstPersonSkeletal->CastShadow = false;

	GetMesh()->SetupAttachment(GetCapsuleComponent());
	GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -GetCapsuleComponent()->GetScaledCapsuleHalfHeight()));
	GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
}

void AFPSCharacterTemplate::OnBeginplay()
{
	//确保人物有效
	GetMesh()->AddTickPrerequisiteActor(this);
	if (IsValid(GetMesh()->GetAnimInstance()))
	{
		MainAnimInstance = GetMesh()->GetAnimInstance();
	}

	//初始化表格信息
	SetMovementModel();

	//初始化枚举信息，设置期望值
	OnGateChanged(DesiredGate);
	OnRotationModeChanged(DesiredRotationMode);
	OnViewModeChanged(ViewMode);
	OnOverlayStateChanged(OverlayState);
	switch (DesiredStance)
	{
	case E_Stance::Standing:
		UnCrouch();
		break;
	case E_Stance::Crouching:
		Crouch();
		break;
	}

	//初始化旋转
	TargetRotation = LastVelocityRotation = LastAccelerationRotation = GetActorRotation();


}

//获取数据表格信息
void AFPSCharacterTemplate::SetMovementModel()
{
	MovementDate = MovementModel.GetRow<FMovementSettings_State>(TEXT("FPSCharacterTemplate Context"));
}

void AFPSCharacterTemplate::ToggleViewMode()
{
	if (CurrentViewMode == EViewMode::FirstPerson)
	{
		SetViewMode(EViewMode::ThirdPerson);
	}
	else
	{
		SetViewMode(EViewMode::FirstPerson);
	}
}

void AFPSCharacterTemplate::SetViewMode(EViewMode NewViewMode)
{
	CurrentViewMode = NewViewMode;

	switch (CurrentViewMode)
	{
	case EViewMode::FirstPerson:
		if (FirstPersonSkeletal) FirstPersonSkeletal->SetVisibility(true);
		GetMesh()->SetOwnerNoSee(true);

		bUseControllerRotationYaw = false;
		CharacterMovement->bOrientRotationToMovement = true;
		//FirstPersonSkeletal->SetHiddenInGame(false);
		//GetMesh()->SetHiddenInGame(true);
		break;

	case EViewMode::ThirdPerson:

		if (FirstPersonSkeletal) FirstPersonSkeletal->SetVisibility(false);
		GetMesh()->SetOwnerNoSee(false);

		bUseControllerRotationYaw = true;
		CharacterMovement->bOrientRotationToMovement = false;
		//FirstPersonSkeletal->SetHiddenInGame(true);
		//GetMesh()->SetHiddenInGame(false);
		break;
	}
}


void AFPSCharacterTemplate::Move(const FInputActionValue& Value)
{
	switch (MovementState)
	{
	case E_MovementState::Grounded:
	case E_MovementState::InAir:
		FVector2D MovementVector = Value.Get<FVector2D>();

		if (Controller != nullptr)
		{
			const FRotator Rotation = Controller->GetControlRotation();
			const FRotator YawRotation(0, Rotation.Yaw, 0);

			const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
			const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

			float SpeedModifier = bIsRunning ? 2.0f : 1.0f;

			AddMovementInput(ForwardDirection, MovementVector.Y * SpeedModifier);
			AddMovementInput(RightDirection, MovementVector.X * SpeedModifier);
		}
		break;
	}
}

void AFPSCharacterTemplate::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AFPSCharacterTemplate::StartJump()
{
	switch (MovementAction)
	{
	case E_MovementAction::None:
		switch (MovementState)
		{
		case E_MovementState::None:
		case E_MovementState::Grounded:
		case E_MovementState::InAir:
			switch (MovementState)
			{
			case E_MovementState::Grounded:
				Jump();
				break;
			}
			break;
		}
		break;
	}
	bCanJump = false;
	/*if (CharacterMovement->IsMovingOnGround())
	{
		bCanJump = true;
		FVector JumpVelocity = FVector(0.f, 0.f, CharacterMovement->JumpZVelocity);
		CharacterMovement->Velocity += JumpVelocity;
	}*/
}

void AFPSCharacterTemplate::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	bCanJump = true;
}

void AFPSCharacterTemplate::ToogleRun()
{
	bIsRunning = !bIsRunning;
	switch (CurrentGate)
	{
	case E_Gate::Walking:
		CurrentGate = E_Gate::Running;
		UpdateGate(E_Gate::Running);
		break;
	case E_Gate::Jogging:
		CurrentGate = E_Gate::Running;
		UpdateGate(E_Gate::Running);
		break;
	case E_Gate::Running:
		CurrentGate = E_Gate::Jogging;
		break;
	}
}

void AFPSCharacterTemplate::StartCrouch(const FInputActionValue& Value)
{
	GetCapsuleComponent()->SetCapsuleHalfHeight(44.0f);

}

void AFPSCharacterTemplate::Slide(const FInputActionValue& Value)
{
	if (Value.Get<bool>() && CanSlide())
	{
		StartSlide();
	}

}

bool AFPSCharacterTemplate::CanSlide() const
{
	return CharacterMovement->IsMovingOnGround() &&
		!bIsSliding &&
		GetVelocity().Size() > 100.0f;
}


void AFPSCharacterTemplate::StartSlide()
{
	if (bIsSliding)return;
	bIsSliding = true;

	GetCapsuleComponent()->SetCapsuleHalfHeight(CapsuleHalfHeightStanding);

	FVector MeshRelativeLocation = GetMesh()->GetRelativeLocation();
	MeshRelativeLocation.Z = CapsuleHalfHeightStanding - (OriginalCapsuleHalfHeight - MeshRelativeLocation.Z);
	GetMesh()->SetRelativeLocation(MeshRelativeLocation);

	FVector SlideDirection = GetVelocity().GetSafeNormal();
	CharacterMovement->AddImpulse(SlideDirection * (Speed / 2), true);

	CharacterMovement->BrakingFrictionFactor = 0.0f;
	CharacterMovement->GroundFriction = 0.0f;

	GetWorld()->GetTimerManager().SetTimer(SlideTimeHandle,
		this,
		&AFPSCharacterTemplate::StopSlide,
		SlideDuration,
		false);
}

void AFPSCharacterTemplate::StopSlide()
{
	if (!bIsSliding)return;

	bIsSliding = false;

	GetCapsuleComponent()->SetCapsuleHalfHeight(OriginalCapsuleHalfHeight);

	FVector MeshRelativeLocation = GetMesh()->GetRelativeLocation();
	MeshRelativeLocation.Z = OriginalCapsuleHalfHeight - (CapsuleHalfHeightStanding - MeshRelativeLocation.Z);
	GetMesh()->SetRelativeLocation(MeshRelativeLocation);

	CharacterMovement->BrakingFrictionFactor = 2.0f;
	CharacterMovement->GroundFriction = 8.0f;

	GetWorld()->GetTimerManager().ClearTimer(SlideTimeHandle);
}


void AFPSCharacterTemplate::StartShoot()
{
}

void AFPSCharacterTemplate::StopShoot()
{
}

void AFPSCharacterTemplate::StartAim()
{
	bIsAiming = true;
	UpdateGate(E_Gate::Walking);

}

void AFPSCharacterTemplate::StopAim()
{
	bIsAiming = false;
	UpdateGate(E_Gate::Jogging);
}

void AFPSCharacterTemplate::Reloading()
{
	bIsReloading = true;
}

void AFPSCharacterTemplate::SwitchWeapon(const FInputActionValue& Value)
{

	int32 ActionValue = UKismetMathLibrary::FTrunc(Value.Get<float>());
	switch (ActionValue)
	{
	case 1:
		EquipedGun = E_Guns::Rifle;
		break;
	case 2:
		EquipedGun = E_Guns::Pistol;
		break;
	case 3:
		EquipedGun = E_Guns::Knife;
		break;
	case 4:
		EquipedGun = E_Guns::Projectile;
		break;
	}
}

void AFPSCharacterTemplate::ToggleView()
{
	ToggleViewMode();
}

//运动模式更改时，通过接口修改枚举信息
void AFPSCharacterTemplate::OnMovementModeChanged(EMovementMode PrevMovementMode, EMovementMode NewMovementMode, uint8 PrevCustomMode, uint8 NewCustomMode)
{
	switch (NewMovementMode)
	{
	case MOVE_Walking:
	case MOVE_NavWalking:
		Set_MovementState_Implementation(E_MovementState::Grounded);
		break;
	case MOVE_Falling:
		Set_MovementState_Implementation(E_MovementState::InAir);
		break;
	}
}

void AFPSCharacterTemplate::OnMovementStateChanged(E_MovementState NewMovementState)
{
	Set_PreviousAndNewValues(MovementState, NewMovementState);
	Set_PreviousAndNewValues(PrevMovementState, NewMovementState);
}

void AFPSCharacterTemplate::OnMovementActionChanged(E_MovementAction NewMovementAction)
{
	E_MovementAction PrevMovementAction;
	Set_PreviousAndNewValues(MovementAction, NewMovementAction);
	Set_PreviousAndNewValues(PrevMovementAction, NewMovementAction);
}

void AFPSCharacterTemplate::OnRotationModeChanged(E_RotationMode NewRotationMode)
{
	E_RotationMode PrevRotationMode;
	Set_PreviousAndNewValues(RotationMode, NewRotationMode);
	Set_PreviousAndNewValues(PrevRotationMode, NewRotationMode);
}

void AFPSCharacterTemplate::OnGateChanged(E_Gate NewGate)
{
	E_Gate PrevGate;
	Set_PreviousAndNewValues(CurrentGate, NewGate);
	Set_PreviousAndNewValues(PrevGate, NewGate);
}

void AFPSCharacterTemplate::OnViewModeChanged(EViewMode NewViewMode)
{
	EViewMode PrevViewMode;
	Set_PreviousAndNewValues(ViewMode, NewViewMode);
	Set_PreviousAndNewValues(PrevViewMode, NewViewMode);
}

void AFPSCharacterTemplate::OnOverlayStateChanged(E_OverlayState NewOverlayState)
{
	E_OverlayState PrevOverlayState;
	Set_PreviousAndNewValues(OverlayState, NewOverlayState);
	Set_PreviousAndNewValues(PrevOverlayState, NewOverlayState);
}

void AFPSCharacterTemplate::UpdateGate(E_Gate Gate)
{
	FGateSetting* CurrentSetting;
	UFPSAnimInstance* AnimInstance = Cast<UFPSAnimInstance>(GetMesh()->GetAnimInstance());
	this->Execute_ReceiveCurrentGate(AnimInstance, Gate);
	if (bool(CurrentSetting = GateSettings.Find(Gate)) == false) return;
	CurrentGate = Gate;
	CurrentSetting = GateSettings.Find(Gate);
	CharacterMovement->MaxWalkSpeed = CurrentSetting->MaxWalkSpeed;
	CharacterMovement->MaxAcceleration = CurrentSetting->MaxAcceleration;
	CharacterMovement->BrakingDecelerationWalking = CurrentSetting->BrakingDeceleration;
	CharacterMovement->BrakingFrictionFactor = CurrentSetting->BrakingFrictionFactor;
	CharacterMovement->BrakingFriction = CurrentSetting->BrakingFriction;
	CharacterMovement->bUseSeparateBrakingFriction = CurrentSetting->bUseSeperateBrakingFriction;
}

void AFPSCharacterTemplate::UpdateCharacterMovement()
{

	//获取允许的运动步态
	E_Gate AllowedGate = GetAllowedGate();
	E_Gate ActualGate = GetActualGate(AllowedGate);

	//判断并将期望步态赋值给实际值
	if (ActualGate != CurrentGate)
	{
		Execute_Set_Gate(this, ActualGate);
	}

	//动态更新数据
	UpdateDynamicMovementSettings(AllowedGate);
}

void AFPSCharacterTemplate::UpdateGroudnedRotation()
{
	switch (MovementAction)
	{
	case E_MovementAction::None:
		if (CanUpdateMovingRotation())
		{
			switch (RotationMode)
			{
			case E_RotationMode::VelocityDirection:
				break;
			case E_RotationMode::LookingDirection:
				switch (CurrentGate)
				{
				case E_Gate::Walking:
				case E_Gate::Jogging:
					SmoothCharacterRotation(FRotator(0, GetControlRotation().Yaw+0.f, 0), 500.f, CalculateGroundedRotationRate());
					break;
				case E_Gate::Running:
					SmoothCharacterRotation(FRotator(0, LastVelocityRotation.Yaw,0),500.f, CalculateGroundedRotationRate());
					break;
				}
				break;
			case E_RotationMode::Aiming:
				break;
			}
		}
		break;
	}
}

bool AFPSCharacterTemplate::CanUpdateMovingRotation()
{
	return ((bIsMoving && bHasMoveMentInput) || Speed > 150.f) && !HasAnyRootMotion();
}

//实时更新人物朝向
void AFPSCharacterTemplate::SmoothCharacterRotation(FRotator Target, float TargetInterpSpeed, float ActorInterpSpeed)
{
	TargetRotation = FMath::RInterpTo(TargetRotation, Target, GetWorld()->GetDeltaSeconds(), TargetInterpSpeed);
	SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, GetWorld()->GetDeltaSeconds(), ActorInterpSpeed));
}


bool AFPSCharacterTemplate::CanRun()
{
	if (bHasMoveMentInput)
	{
		switch (RotationMode)
		{
		case E_RotationMode::VelocityDirection:
			return MovementInputAmount > .1f;
			break;
		case E_RotationMode::LookingDirection:
			FRotator CharacterRot = FRotationMatrix::MakeFromX(CharacterMovement->GetCurrentAcceleration()).Rotator();
			FRotator ControlRot = GetControlRotation();
			return (MovementInputAmount > .1f) && (abs((CharacterRot - ControlRot).Yaw) < 50.f);
			break;
		case E_RotationMode::Aiming:
			return false;
			break;
		}
	}
	else
	{
		return false;
	}
	return false;
}

E_Gate AFPSCharacterTemplate::GetAllowedGate()
{
	switch (Stance)
	{
	case E_Stance::Standing:
		switch (RotationMode)
		{
		case E_RotationMode::VelocityDirection:
		case E_RotationMode::LookingDirection:
			switch (CurrentGate)
			{
			case E_Gate::Walking:
				return E_Gate::Walking;
				break;
			case E_Gate::Jogging:
				return E_Gate::Jogging;
				break;
			case E_Gate::Running:
				if (CanRun())
				{
					return E_Gate::Running;
				}
				else
				{
					return E_Gate::Jogging;
				}
				break;
			}
			break;
		case E_RotationMode::Aiming:
			switch (CurrentGate)
			{
			case E_Gate::Walking:
				return E_Gate::Walking;
				break;
			case E_Gate::Jogging:
			case E_Gate::Running:
				return E_Gate::Running;
				break;
			}
			break;
		}
		break;
	case E_Stance::Crouching:
		switch (CurrentGate)
		{
		case E_Gate::Walking:
			return E_Gate::Walking;
			break;
		case E_Gate::Jogging:
		case E_Gate::Running:
			return E_Gate::Running;
			break;
		}
		break;
	}
	return E_Gate();
}

E_Gate AFPSCharacterTemplate::GetActualGate(E_Gate AllowedGate)
{
	float LocalWalkSpeed = CurrentMovementSettings.WalkSpeed;
	float LocalJogSpeed = CurrentMovementSettings.JogSpeed;
	float LocalRunSpeed = CurrentMovementSettings.RunSpeed;

	if (Speed >= LocalJogSpeed + 10.f)
	{
		switch (CurrentGate)
		{
		case E_Gate::Walking:
		case E_Gate::Jogging:
			return E_Gate::Jogging;
			break;
		case E_Gate::Running:
			return E_Gate::Running;
			break;
		}
	}
	else
	{
		if (Speed >= LocalWalkSpeed + 10.f)
		{
			return E_Gate::Jogging;
		}
		else
		{
			return E_Gate::Walking;
		}
	}
	return E_Gate::Walking;

}

//数据表里的数值动态更新到角色移动
void AFPSCharacterTemplate::UpdateDynamicMovementSettings(E_Gate AllowGate)
{
	CurrentMovementSettings = GetTargetMovementSettings();
	switch (AllowGate)
	{
	case E_Gate::Walking:
		CharacterMovement->MaxWalkSpeed = CharacterMovement->MaxWalkSpeedCrouched = CurrentMovementSettings.WalkSpeed;
		break;
	case E_Gate::Jogging:
		CharacterMovement->MaxWalkSpeed = CharacterMovement->MaxWalkSpeedCrouched = CurrentMovementSettings.JogSpeed;
		break;
	case E_Gate::Running:
		CharacterMovement->MaxWalkSpeed = CharacterMovement->MaxWalkSpeedCrouched = CurrentMovementSettings.RunSpeed;
		break;
	}

	FVector CurvesVector = CurrentMovementSettings.MovementCurves->GetVectorValue(GetMappedSpeed());
	CharacterMovement->MaxAcceleration = CurvesVector.X;
	CharacterMovement->BrakingDecelerationWalking = CurvesVector.Y;
	CharacterMovement->GroundFriction = CurvesVector.Z;
}

//数据表里的数据同步到结构体
FMovementSettings AFPSCharacterTemplate::GetTargetMovementSettings()
{
	switch (RotationMode)
	{
	case E_RotationMode::VelocityDirection:
		switch (Stance)
		{
		case E_Stance::Standing:
			return MovementDate->VelocityDirection.Standing;
			break;
		case E_Stance::Crouching:
			return MovementDate->VelocityDirection.Crouching;
			break;
		}
		break;
	case E_RotationMode::LookingDirection:
		switch (Stance)
		{
		case E_Stance::Standing:
			return MovementDate->LookingDirection.Standing;
			break;
		case E_Stance::Crouching:
			return MovementDate->LookingDirection.Crouching;
			break;
		}
		break;
	case E_RotationMode::Aiming:
		switch (Stance)
		{
		case E_Stance::Standing:
			return MovementDate->Aiming.Standing;
			break;
		case E_Stance::Crouching:
			return MovementDate->Aiming.Crouching;
			break;
		}
		break;
	}
	return FMovementSettings();
}

float AFPSCharacterTemplate::GetMappedSpeed()
{
	float LocWalkSpeed = CurrentMovementSettings.WalkSpeed;
	float LocJogSpeed = CurrentMovementSettings.JogSpeed;
	float LocRunSpeed = CurrentMovementSettings.RunSpeed;
	if (Speed > LocRunSpeed)
	{
		return static_cast<float>(UKismetMathLibrary::MapRangeClamped(Speed, LocJogSpeed, LocRunSpeed, 2, 3));
	}
	else
	{
		if (Speed > LocWalkSpeed)
		{
			return static_cast<float>(UKismetMathLibrary::MapRangeClamped(Speed, LocWalkSpeed, LocJogSpeed, 1, 2));
		}
		else
		{
			return static_cast<float>(UKismetMathLibrary::MapRangeClamped(Speed, 0, LocWalkSpeed, 0, 1));
		}
	}
}



void AFPSCharacterTemplate::SetEssentialValue()
{
	//获取每帧加速度
	Acceleration = CalculateAcceleration();
	//储存速度方向旋转值
	CalculateSpeedRotator();
	//判断有无键盘输入，然后储存键盘输入的方向对应的旋转值
	CalculateInputRotator();

	//计算控制旋转的速度大小
	AimYaw = ((GetControlRotation().Yaw - PreviousAimYaw) / GetWorld()->GetDeltaSeconds());
}

void AFPSCharacterTemplate::CalculateInputRotator()
{
	MovementInputAmount = CharacterMovement->GetCurrentAcceleration().Size() / CharacterMovement->GetMaxAcceleration();
	bHasMoveMentInput = MovementInputAmount > 0;
	if (bHasMoveMentInput)
	{
		FVector CurrAcc = CharacterMovement->GetCurrentAcceleration();
		LastAccelerationRotation = CurrAcc.ToOrientationRotator();
	}
}

void AFPSCharacterTemplate::CalculateSpeedRotator()
{
	Speed = FVector(GetVelocity().X, GetVelocity().Y, 0).Size();
	if (Speed > 1)
	{
		bIsMoving = true;
		if (bIsMoving)
		{
			LastVelocityRotation = FRotationMatrix::MakeFromX(GetVelocity()).Rotator();
		}
	}
}

float AFPSCharacterTemplate::CalculateGroundedRotationRate()
{
	return CurrentMovementSettings.RotationRateCurves->GetFloatValue(GetMappedSpeed())*UKismetMathLibrary::MapRangeClamped(AimYaw, 0.f, 300.f, 1.f, 3.f);

}

FVector AFPSCharacterTemplate::CalculateAcceleration()
{
	return FVector((GetVelocity() - PreviousVelocity) / (GetWorld()->GetDeltaSeconds()));
}

void AFPSCharacterTemplate::CacheValues()
{
	PreviousVelocity = GetVelocity();
	PreviousAimYaw = GetControlRotation().Yaw;
}

void AFPSCharacterTemplate::Get_CameraParameters_Implementation(double& TP_FOV, double& FP_FOV, bool& RightShoulder)
{
	TP_FOV = ThirdPersonFOV;
	FP_FOV = FirstPersonFOV;
	RightShoulder = IsRightShoulder;

}

FVector AFPSCharacterTemplate::Get_FP_CameraTarget_Implementation()
{
	return GetMesh()->GetSocketLocation(TEXT("SOCKET_Camera"));
}

FTransform AFPSCharacterTemplate::Get_3P_PivotTarget_Implementation()
{
	FVector HeadVector = GetMesh()->GetSocketLocation(TEXT("head"));
	FVector RootVector = GetMesh()->GetSocketLocation(TEXT("root"));
	FVector AbsVector = (HeadVector + RootVector) / 2;
	return FTransform(GetActorRotation(), AbsVector);
}

void AFPSCharacterTemplate::Get_3P_TraceParams_Implementation(FVector& TraceOrigin, double& TraceRadius, TEnumAsByte<ETraceTypeQuery>& TraceChannel)
{
	if (IsRightShoulder)
	{
		TraceOrigin = GetMesh()->GetSocketLocation(TEXT("TP_CameraTrace_R"));
		TraceRadius = 15.f;
		TraceChannel = ETraceTypeQuery::TraceTypeQuery1;
	}
	else
	{
		TraceOrigin = GetMesh()->GetSocketLocation(TEXT("TP_CameraTrace_L"));
		TraceRadius = 15.f;
		TraceChannel = ETraceTypeQuery::TraceTypeQuery1;
	}
}

//修改枚举的变化并同步至动画蓝图
void AFPSCharacterTemplate::Get_CurrentState_Implementation(TEnumAsByte<EMovementMode>& OutPawnMovementMode, E_MovementState& OutMovementState, E_MovementState& OutPreviousMovementState, E_MovementAction& OutMovementAction, E_RotationMode& OutRotationMode, E_Gate& OutActualGate, E_Stance& OutActualStance, EViewMode& OutViewMode, E_OverlayState& OutOverlayState)
{
	OutPawnMovementMode = CharacterMovement->MovementMode;
	OutMovementState = this->MovementState;
	OutPreviousMovementState = this->PrevMovementState;
	OutMovementAction = this->MovementAction;
	OutRotationMode = this->RotationMode;
	OutActualGate = this->CurrentGate;
	OutActualStance = this->Stance;
	OutViewMode = this->ViewMode;
	OutOverlayState = this->OverlayState;
}

//传入基本信息至接口（Tick）
void AFPSCharacterTemplate::Get_EssentialValues_Implementation(FVector& OutVelocity, FVector& OutAcceleration, FVector& OutMovementInput, bool& OutIsMoving, bool& OutHasMovementInput, float& OutSpeed, float& OutMovementInputAmount, FRotator& OutAimingRotation, float& OutAimYawRate)
{
	OutVelocity = GetVelocity();
	OutAcceleration = this->Acceleration;
	OutMovementInput = CharacterMovement->GetCurrentAcceleration();
	OutHasMovementInput = this->bHasMoveMentInput;
	OutIsMoving = this->bIsMoving;
	OutSpeed = this->Speed;
	OutMovementInputAmount = this->MovementInputAmount;
	OutAimingRotation = GetControlRotation();
	OutAimYawRate = this->AimYaw;
}

void AFPSCharacterTemplate::Get_BoolValues_Implementation(bool& OutIsMoving, bool& OutIsRunning, bool& OutIsSliding, bool& OutIsAiming, bool& OutIsReloading)
{
	OutIsMoving = this->bIsMoving;
	OutIsRunning = this->bIsRunning;
	OutIsSliding = this->bIsSliding;
	OutIsAiming = this->bIsAiming;
	OutIsReloading = this->bIsReloading;
}

void AFPSCharacterTemplate::Set_MovementState_Implementation(E_MovementState NewMovementState)
{
	if (CharacterMacros::IsDifferent(NewMovementState, MovementState))
	{
		OnMovementStateChanged(NewMovementState);
	}
}

void AFPSCharacterTemplate::Set_MovementAction_Implementation(E_MovementAction NewMovementAction)
{
	if (CharacterMacros::IsDifferent(NewMovementAction, MovementAction))
	{
		OnMovementActionChanged(NewMovementAction);
	}
}

void AFPSCharacterTemplate::Set_RotationMode_Implementation(E_RotationMode NewRotationMode)
{
	if (CharacterMacros::IsDifferent(NewRotationMode, RotationMode))
	{
		OnRotationModeChanged(NewRotationMode);
	}
}

void AFPSCharacterTemplate::Set_Gate_Implementation(E_Gate NewGate)
{
	if (CharacterMacros::IsDifferent(NewGate, CurrentGate))
	{
		OnGateChanged(NewGate);
	}
}

void AFPSCharacterTemplate::Set_ViewMode_Implementation(EViewMode NewViewMode)
{
	if (CharacterMacros::IsDifferent(NewViewMode, ViewMode))
	{
		OnViewModeChanged(NewViewMode);
	}
}

void AFPSCharacterTemplate::Set_OverlayState_Implementation(E_OverlayState NewOverlayState)
{
	if (CharacterMacros::IsDifferent(NewOverlayState, OverlayState))
	{
		OnOverlayStateChanged(NewOverlayState);
	}
}


void AFPSCharacterTemplate::FixDiagonalGamepadValues(float YIn, float XIn, double& YOut, double& XOut)
{
	YOut = FMath::Clamp(YIn * UKismetMathLibrary::MapRangeClamped(abs(XIn), 0.f, 0.6f, 1.f, 1.2f), -1.f, 1.f);
	XOut = FMath::Clamp(XIn * UKismetMathLibrary::MapRangeClamped(abs(YIn), 0.f, 0.6f, 1.f, 1.2f), -1.f, 1.f);
}
