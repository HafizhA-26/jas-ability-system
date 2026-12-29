// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemComponent.h"
#include "JASGamplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class JUSTASWORD_API UJASGamplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability UI")
	bool ShouldShowInAbilitiesUI = false;

public:

	UJASGamplayAbility();

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void GetCooldownAndBaseCooldown(FGameplayAbilitySpecHandle Handle, const UAbilitySystemComponent* AbilitySystem, float& TimeRemaining, float& CooldownDuration) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	FGameplayTagContainer GetActivationOwnedTags() const;
};
