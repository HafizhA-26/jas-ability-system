// Fill out your copyright notice in the Description page of Project Settings.


#include "JustASword/GAS/Abilities/JASGamplayAbility.h"

UJASGamplayAbility::UJASGamplayAbility()
{
	ActivationOwnedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("GameplayAbility.Active")));
}

void UJASGamplayAbility::GetCooldownAndBaseCooldown(FGameplayAbilitySpecHandle Handle, const UAbilitySystemComponent* AbilitySystem, float& TimeRemaining, float& CooldownDuration) const
{
	if (!AbilitySystem->AbilityActorInfo.Get()) return;

	const FGameplayAbilityActorInfo* ActorInfo = AbilitySystem->AbilityActorInfo.Get();

	GetCooldownTimeRemainingAndDuration(Handle, ActorInfo, TimeRemaining, CooldownDuration);
}

FGameplayTagContainer UJASGamplayAbility::GetActivationOwnedTags() const
{
	return ActivationOwnedTags;
}
