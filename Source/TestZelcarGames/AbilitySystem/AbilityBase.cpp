// Copyright (c) 2025, Lucas Villalva. All rights reserved


#include "AbilityBase.h"

#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

UAbilityBase::UAbilityBase()
{
	AbilityName = "Unnamed";
	Cooldown = 2.0f;
	ResourceCosts = FPlayerResources(0, 1.0f);
	LastTimeUsed = 0.0f;
	bIsOnCooldown = false;
	AbilityState = EAbilityState::Available;
}

void UAbilityBase::Initialize(AActor* abilityOwner, int32 Index)
{
	this->AbilityOwner = Cast<ACharacter>(abilityOwner);
	if (this->AbilityOwner)
	{
		OwnerPlayerState = Cast<AExtendedPlayerState>(this->AbilityOwner->GetPlayerState());
	}
}

bool UAbilityBase::CanActivate() const
{
	if (bIsOnCooldown || !OwnerPlayerState)
	{
		return false;
	}
	
	if (OwnerPlayerState->GetResourceValue() < ResourceCosts)
	{
		UE_LOG(LogTemp, Warning, TEXT("Not enough resources"));
		return false;
	}
	
	return true;
}

bool UAbilityBase::Activate()
{
	if (!OwnerPlayerState || bIsOnCooldown)
	{
		return false;
	}
	if (!CanActivate())
	{
		return false;
	}

	ConsumeResources();
	Execute();
	StartCooldown();

	return true;
}

bool UAbilityBase::IsInCooldown() const
{
	return bIsOnCooldown;
}

void UAbilityBase::ConsumeResources()
{
	if (!OwnerPlayerState)
	{
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Consuming resources"));

	OwnerPlayerState->ModifyResourceValue(ResourceCosts);
}

void UAbilityBase::StartCooldown()
{
	if (!AbilityOwner)
	{
		return;
	}

	UWorld* World = AbilityOwner->GetWorld();
	if (!World)
	{
		return;
	}
	
	bIsOnCooldown = true;
	AbilityState = EAbilityState::Cooldown;
	if (AbilityOwner->HasAuthority())
	{
		OnRep_AbilityState();
	}
	World->GetTimerManager().SetTimer(
		TimerHandle,
		FTimerDelegate::CreateUObject(this, &UAbilityBase::EndCooldown),
		Cooldown,
		false
		);
}

void UAbilityBase::EndCooldown()
{
	bIsOnCooldown = false;
	AbilityState = EAbilityState::Available;
	if (AbilityOwner->HasAuthority())
	{
		OnRep_AbilityState();
	}
}

void UAbilityBase::OnRep_AbilityState()
{
	OnAbilityStateChange.Broadcast(Cooldown, AbilityName, AbilityState);
	//add a screen message to show the ability name and the state using GEngine
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, *FString::Printf(TEXT("STATE CHANGED Ability %s"), *AbilityName.ToString()));
	}
}

void UAbilityBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UAbilityBase, AbilityState);
}


