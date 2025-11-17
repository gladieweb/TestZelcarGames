// Copyright (c) 2025, Lucas Villalva. All rights reserved

#include "AbilityComponent.h"

#include "AbilityBase.h"
#include "GameFramework/Character.h"
#include "Net/UnrealNetwork.h"

// Sets default values for this component's properties
UAbilityComponent::UAbilityComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	bReplicateUsingRegisteredSubObjectList = true;
	// ...
}


// Called when the game starts
void UAbilityComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UAbilityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAbilityComponent::InitializeAbilities(AExtendedPlayerState* ExtendedPlayerState )
{
	OwnerPlayerState = ExtendedPlayerState;
	auto Owner = GetOwner();
	if (!Owner) return;
	ActiveAbilities.Empty();
	
	int32 Index = 0;
	for (const TSubclassOf<UAbilityBase>& AbilityClass : AbilityClasses)
	{
		UAbilityBase* NewAbility = NewObject<UAbilityBase>(this, AbilityClass);
		if (!NewAbility) break;
		
		NewAbility->Initialize(Owner,Index);
		ActiveAbilities.Add(NewAbility);
		AddReplicatedSubObject(NewAbility);
		
		UE_LOG(LogTemp, Warning, TEXT("Ability %s initialized"), *NewAbility->AbilityName.ToString());

		Index++;
	}
}

void UAbilityComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UAbilityComponent, ActiveAbilities);
}

void UAbilityComponent::ServerActivateAbility_Implementation(int32 Index)
{
	if (Index < 0 || Index >= ActiveAbilities.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid ability index"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Ability %s activated"), *ActiveAbilities[Index]->AbilityName.ToString());
	if (UAbilityBase* Ability = ActiveAbilities[Index])
	{
		Ability->Activate();
	}
}

