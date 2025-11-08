

#include "FPSAnimInstance.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Character/FPSCharacterTemplate.h"

UFPSAnimInstance::UFPSAnimInstance()
{
	bIsInAir = false;
	bIsAiming = false;
}

void UFPSAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	if (IsValid(TryGetPawnOwner()))
	{
		Character = Cast<ACharacter>(TryGetPawnOwner());
	}
	//GetCharacterMovement();
}

void UFPSAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	DeltaTimeX = DeltaSeconds;
	if (DeltaTimeX != 0)
	{
		if (IsValid(Character))
			UpdateCharacterInformation();
		switch (MovementState)
		{
		case E_MovementState::None:
			break;
		case E_MovementState::Grounded:
			bShouldMove = ShouldMoveCheck();
			if (bShouldMove)
			{
				UpdateMovementValues();
				UpdateRotationValues();
			}
			break;
		case E_MovementState::InAir:
			break;
		case E_MovementState::Striding:
			break;
		case E_MovementState::Ragdoll:
			break;
		}
	}
}

//void UFPSAnimInstance::GetCharacterMovement()
//{
//    OwningPawn = TryGetPawnOwner();
//
//    if (!OwningPawn) return;
//
//    Speed = OwningPawn->GetVelocity().Size2D();
//
//    Direction = CalculateDirection(OwningPawn->GetVelocity(), OwningPawn->GetActorRotation());
//    FPSCharacter = Cast<AFPSCharacterTemplate>(OwningPawn);
//
//    if (FPSCharacter)
//    {
//        bIsAiming = FPSCharacter->IsAiming();
//        bIsRunning = FPSCharacter->IsRunning();
//    }
//
//    bIsInAir = OwningPawn->GetMovementComponent() && OwningPawn->GetMovementComponent()->IsFalling();
//}

//通过钳制信息获取对映的曲线值
float UFPSAnimInstance::GetAnimCurveClamped(FName Name, float Bias, float ClampMin, float ClampMax)
{
	return FMath::Clamp(GetCurveValue(Name) + Bias, ClampMin, ClampMax);
}

void UFPSAnimInstance::UpdateCharacterInformation()
{
	if (IsValid(Character) && Character->GetClass()->ImplementsInterface(UALS_CharacterInterface::StaticClass()))
	{
		IALS_CharacterInterface::Execute_Get_EssentialValues(Character, CharacterVelocity, Acceleration, MovementInput, bIsMoving, bHasMovementInput, Speed, MovementInputAmount, AimingRotation, AimYawRate);
		IALS_CharacterInterface::Execute_Get_CurrentState(Character, PawnMovementMode, MovementState, PrevMovementState, MovementAction, RotationMode, CuttentGate, ActualStance, ViewMode, OverlayState);
	}
}

void UFPSAnimInstance::UpdateMovementValues()
{
	//利用插值过渡设置速度动画混合
	VelocityBlend = InterpVelocityBlend(VelocityBlend, CalculateVelocityBlend(), DeltaTimeX, VelocityBlendInterpSpeed);
	//计算对角线上的脚步混合
	DiagonalScaleAmount = CalculateDiagonalAmount();

	RelativeAcceleration = CalculateRelativeAccelerationAmount();

	//四个方向加速度平滑过渡计算偏移量
	LeanAmount = InterpLeanAmount(LeanAmount, FLeanAmount(RelativeAcceleration.Y, RelativeAcceleration.X), DeltaTimeX, GroundedLeanInterpSpeed);

	WalkRunBlend = CalculateWalkRunBlend();

	StrideBlend = CalculateStrideBlend();

	StandPlayRate = CalculateStandingPlayRate();
	CrouchPlayRate = CalculateCrouchingPlayRate();
}

void UFPSAnimInstance::UpdateRotationValues()
{


}

E_MovementDirection UFPSAnimInstance::CalculateMovementDirection()
{
	switch (CuttentGate)
	{
	case E_Gate::Walking:
	case E_Gate::Jogging:
		switch (RotationMode)
		{
		case E_RotationMode::VelocityDirection:
			return E_MovementDirection::Forward;
			break;
		case E_RotationMode::LookingDirection:
			break;
		case E_RotationMode::Aiming:
			break;
		}
		break;
	case E_Gate::Running:
		return E_MovementDirection::Forward;
		break;
	}
	UKismetMathLibrary::NormalizedDeltaRotator(CharacterVelocity.ToOrientationRotator(), AimingRotation);
	
}

//计算对角线的数值
float UFPSAnimInstance::CalculateDiagonalAmount()
{
	return DiagonalScaleAmountCurves->GetFloatValue(abs(VelocityBlend.F + VelocityBlend.B));
}

//以加速度创立局部坐标系，表示加速度的方向并归一化加速度值
FVector UFPSAnimInstance::CalculateRelativeAccelerationAmount()
{
	if (FVector::DotProduct(Acceleration, CharacterVelocity) > 0)
	{
		return Character->GetActorRotation().UnrotateVector(Acceleration.GetClampedToMaxSize(Character->GetCharacterMovement()->GetMaxAcceleration()) / Character->GetCharacterMovement()->GetMaxAcceleration());
	}
	else
	{
		return Character->GetActorRotation().UnrotateVector(Acceleration.GetClampedToMaxSize(Character->GetCharacterMovement()->GetMaxBrakingDeceleration()) / Character->GetCharacterMovement()->GetMaxBrakingDeceleration());
	}
}

//检验人物是否移动
bool UFPSAnimInstance::ShouldMoveCheck()
{
	return (bIsMoving && bHasMovementInput) || Speed > 150.f;
}

FVelocityBlend UFPSAnimInstance::CalculateVelocityBlend()
{
	FVector LocRelativeVelocityDir = Character->GetActorRotation().UnrotateVector(CharacterVelocity.GetSafeNormal());
	float Sum = abs(LocRelativeVelocityDir.X) + abs(LocRelativeVelocityDir.Y) + abs(LocRelativeVelocityDir.Z);
	FVector RelativeDirection = LocRelativeVelocityDir / Sum;
	FVelocityBlend Blend;
	Blend.F = FMath::Clamp(LocRelativeVelocityDir.X, 0, 1);
	Blend.B = abs(FMath::Clamp(LocRelativeVelocityDir.X, -1, 0));
	Blend.L = abs(FMath::Clamp(LocRelativeVelocityDir.Y, -1, 0));
	Blend.R = FMath::Clamp(LocRelativeVelocityDir.Y, 0, 1);

	return Blend;
}

//速度方向混合数值过渡
FVelocityBlend UFPSAnimInstance::InterpVelocityBlend(FVelocityBlend Current, FVelocityBlend Target, float DeltaTime, float InterpSpeed)
{
	FVelocityBlend Blend;
	Blend.F = FMath::FInterpTo(Current.F, Target.F, DeltaTime, InterpSpeed);
	Blend.B = FMath::FInterpTo(Current.B, Target.B, DeltaTime, InterpSpeed);
	Blend.L = FMath::FInterpTo(Current.L, Target.L, DeltaTime, InterpSpeed);
	Blend.R = FMath::FInterpTo(Current.R, Target.R, DeltaTime, InterpSpeed);

	return Blend;
}

//过渡偏移值
FLeanAmount UFPSAnimInstance::InterpLeanAmount(FLeanAmount Current, FLeanAmount Target, float DeltaTime, float InterpSpeed)
{
	FLeanAmount Lean;
	Lean.LR = FMath::FInterpTo(Current.LR, Target.LR, DeltaTime, InterpSpeed);
	Lean.FB = FMath::FInterpTo(Current.FB, Target.FB, DeltaTime, InterpSpeed);
	return Lean;
}

//通过gate修改walk和run的混合比例
float UFPSAnimInstance::CalculateWalkRunBlend()
{
	switch (CuttentGate)
	{
	case E_Gate::Walking:
		return 0;
		break;
	case E_Gate::Jogging:
	case E_Gate::Running:
		return 1;
		break;
	}
	return 0;
}

//计算步距
float UFPSAnimInstance::CalculateStrideBlend()
{

	return FMath::Lerp((FMath::Lerp(StrideBlendNWalk->GetFloatValue(Speed), StrideBlendNRun->GetFloatValue(Speed), GetAnimCurveClamped(TEXT("Weight_Gate"), -1.f, 0, 1.f))), StrideBlendCWalk->GetFloatValue(Speed), GetCurveValue(TEXT("BasePose_CLF")));

}

//计算播放率
float UFPSAnimInstance::CalculateStandingPlayRate()
{
	float Lerp1 = FMath::Lerp(Speed / AnimatedWalkSpeed, Speed / AnimatedJogpeed, GetAnimCurveClamped(TEXT("Widget_Gate"), -1.f, 0, 1.f));
	float Blend1 = StrideBlend / FMath::Lerp(Lerp1, Speed / AnimatedRunpeed, GetAnimCurveClamped(TEXT("Widget_Gate"), -2.f, 0, 1.f));
	//return FMath::Clamp(Blend1 / GetOwningComponent()->GetRelativeScale3D().Z, 0, 3.f);
	return FMath::Clamp(Blend1, 0, 3.f);
}

//计算蹲伏状态播放率
float UFPSAnimInstance::CalculateCrouchingPlayRate()
{
	return FMath::Clamp((Speed / AnimatedCrouchpeed) / StrideBlend, 0, 2.f);
}

void UFPSAnimInstance::ReceiveEquipedGun_Implementation(E_Guns EquipedGun)
{
	EquipGun = EquipedGun;
}

void UFPSAnimInstance::ReceiveCurrentGate_Implementation(E_Gate Gate)
{
	CuttentGate = Gate;
}

