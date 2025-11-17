// Copyright (c) 2025, Lucas Villalva. All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "ExtendedPlayerState.h"
#include "AbilityState.h"
#include "UObject/NoExportTypes.h"
#include "AbilityBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FOnAbilityStateChange,
	float, remainingTime,
	FName, name,
	EAbilityState, state
);
/**
 * 
 */
UCLASS(BlueprintType ,Blueprintable, Abstract)
class TESTZELCARGAMES_API UAbilityBase : public UObject
{
	GENERATED_BODY()
	
public:
	UAbilityBase();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	FName AbilityName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	float Cooldown;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	FPlayerResources ResourceCosts;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Ability")
	float LastTimeUsed;

	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	bool bIsOnCooldown;

	virtual void Initialize(AActor* abilityOwner, int32 Index);
	virtual bool CanActivate() const;
	virtual bool Activate();
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category= "Abilities")
	void Execute();
	virtual bool IsInCooldown() const;

protected:
	UPROPERTY(BlueprintReadOnly)
	ACharacter* AbilityOwner;

	UPROPERTY(BlueprintReadOnly)
	AExtendedPlayerState* OwnerPlayerState;
	
	FTimerHandle TimerHandle;
	
	virtual void ConsumeResources();
	virtual void StartCooldown();
	virtual void EndCooldown();

	UPROPERTY(ReplicatedUsing=OnRep_AbilityState, BlueprintReadOnly)
	EAbilityState AbilityState;
	
	UFUNCTION()
	void OnRep_AbilityState();

	UPROPERTY(BlueprintAssignable , Category= "Abilities")
	FOnAbilityStateChange OnAbilityStateChange;

	virtual bool IsSupportedForNetworking() const override {return true;}
};
