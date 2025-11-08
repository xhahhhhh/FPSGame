#pragma once

UENUM(BlueprintType)
enum class EViewMode : uint8
{
	FirstPerson UMETA(DisplayName = "FirstPerson"),
	ThirdPerson UMETA(DisplayName = "ThirdPerson")
};

UENUM(BlueprintType)
enum class E_Guns :uint8
{
	Rifle UMETA(DisplayName = "Rifle"),
	Pistol UMETA(DisplayName = "Pistol"),
	Knife UMETA(DisplayName = "Knife"),
	Projectile UMETA(DisplayName = "Knife")
};

UENUM(BlueprintType)
enum class E_Gate :uint8
{
	Walking UMETA(DisplayName = "Walking"),
	Jogging UMETA(DisplayName = "Jogging"),
	Running UMETA(DisplayName = "Running")
};

UENUM(BlueprintType)
enum class E_MovementAction :uint8
{
	None UMETA(DisplayName = "None"),
	Stride UMETA(DisplayName = "Stride"),
	Rolling UMETA(DisplayName = "Rolling"),
	GettingUp UMETA(DisplayName = "GettingUp"),
	Sliding UMETA(DisplayName = "Sliding")
};

UENUM(BlueprintType)
enum class E_MovementState :uint8
{
	None UMETA(DisplayName = "None"),
	Grounded UMETA(DisplayName = "Grounded"),
	InAir UMETA(DisplayName = "InAir"),
	Striding UMETA(DisplayName = "Striding"),
	Ragdoll UMETA(DisplayName = "Ragdoll")
};

UENUM(BlueprintType)
enum class E_OverlayState :uint8
{
	None UMETA(DisplayName = "None"),
};

UENUM(BlueprintType)
enum class E_RotationMode :uint8
{
	VelocityDirection UMETA(DisplayName = "VelocityDirection"),
	LookingDirection UMETA(DisplayName = "LookingDirection"),
	Aiming UMETA(DisplayName = "Aiming")
};

UENUM(BlueprintType)
enum class E_Stance :uint8
{
	Standing UMETA(DisplayName = "Standing"),
	Crouching UMETA(DisplayName = "Crouching")
};

UENUM(BlueprintType)
enum class E_AnimFeatureExample :uint8
{
	StrideBlending UMETA(DisplayName = "StrideBlending"),
	AdditiveLeaning UMETA(DisplayName = "AdditiveLeaning"),
	SprintImpulse UMETA(DisplayName = "SprintImpulse")
};

//UENUM(BlueprintType)
//enum class E_FootstepType :uint8
//{
//	StrideBlending UMETA(DisplayName = "StrideBlending"),
//	AdditiveLeaning UMETA(DisplayName = "AdditiveLeaning"),
//	SprintImpulse UMETA(DisplayName = "SprintImpulse")
//};

//UENUM(BlueprintType)
//enum class E_GroundedEntryState :uint8
//{
//	StrideBlending UMETA(DisplayName = "StrideBlending"),
//	AdditiveLeaning UMETA(DisplayName = "AdditiveLeaning"),
//	SprintImpulse UMETA(DisplayName = "SprintImpulse")
//};

//UENUM(BlueprintType)
//enum class E_HipsDirection :uint8
//{
//	StrideBlending UMETA(DisplayName = "StrideBlending"),
//	AdditiveLeaning UMETA(DisplayName = "AdditiveLeaning"),
//	SprintImpulse UMETA(DisplayName = "SprintImpulse")
//};

UENUM(BlueprintType)
enum class E_MovementDirection :uint8
{
	Forward UMETA(DisplayName = "Forward"),
	Right UMETA(DisplayName = "Right"),
	Left UMETA(DisplayName = "Left"),
	Backward UMETA(DisplayName = "Backward")
};

UENUM(BlueprintType)
enum class E_LocomotionDirections :uint8
{
	Fwd UMETA(DisplayName = "Fwd"),
	Bwd UMETA(DisplayName = "Bwd"),
	Left UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right")
};
