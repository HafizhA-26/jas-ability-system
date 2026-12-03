// Fill out your copyright notice in the Description page of Project Settings.


#include "JustASword/GAS/Abilities/JASGamplayAbility.h"

void UJASGamplayAbility::GetCooldownAndBaseCooldown(FGameplayAbilitySpecHandle Handle, const UAbilitySystemComponent* AbilitySystem, float& TimeRemaining, float& CooldownDuration) const
{
	if (!AbilitySystem->AbilityActorInfo.Get()) return;

	const FGameplayAbilityActorInfo* ActorInfo = AbilitySystem->AbilityActorInfo.Get();

	GetCooldownTimeRemainingAndDuration(Handle, ActorInfo, TimeRemaining, CooldownDuration);
}

bool UpdateWallRun(const FVector& CurrentVelocity, const FVector& WallNormal, const FVector& MoveInput, float TimeOnWall, float DeltaTime, FVector& OutVelocity)
{
	// Assumed config var
	const float WallStickForce = 200.f;
	const float MaxWallRunTime = 5.f;
	const float MinWallSpeed = 500.f;
	const float TargetWallSpeed = 800.f;

	const FVector InputDir = MoveInput.GetSafeNormal2D();
	const FVector WallNormal2D = WallNormal.GetSafeNormal2D();

	OutVelocity = CurrentVelocity;

	// No Input and Wall Angle Validation (Must Vertical Wall)
	if (MoveInput.IsNearlyZero() || WallNormal.IsNearlyZero() || FMath::Abs(WallNormal.Z) > 0.4f) 
		return false;

	// Max run time validation
	if (TimeOnWall >= MaxWallRunTime)
	{
		OutVelocity += WallNormal2D * 80.f; // Small force to get away from the wall 
		return false;
	}

	const FVector ProjectedV = FVector::VectorPlaneProject(CurrentVelocity, WallNormal);
	const float HorizontalSpeed = ProjectedV.Size2D();

	// Check if current velocity able to put player run on the wall
	if (HorizontalSpeed < MinWallSpeed)
		return false;

	const FVector WallTangentDir = FVector(ProjectedV.X, ProjectedV.Y, 0.f);

	const float DesiredSpeed = FMath::FInterpTo(HorizontalSpeed, TargetWallSpeed, DeltaTime, 5.f);
	FVector NewVelocity = WallTangentDir * DesiredSpeed;

	const float TimeRatio = TimeOnWall / MaxWallRunTime;
	const float TargetVerticalSpeed = (TimeRatio > 0.6f) ? FMath::GetMappedRangeValueClamped(FVector2D(0.75, 1.f), FVector2D(0.f, -250.f), TimeRatio) : 0.f;

	NewVelocity.Z = FMath::FInterpTo(CurrentVelocity.Z, TargetVerticalSpeed, DeltaTime, 10.f);
	NewVelocity -= WallNormal * WallStickForce;

	OutVelocity = NewVelocity;
	return true;
}
