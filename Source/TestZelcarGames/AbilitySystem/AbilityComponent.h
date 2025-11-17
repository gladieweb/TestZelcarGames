// Copyright (c) 2025, Lucas Villalva. All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "ExtendedPlayerState.h"
#include "Components/ActorComponent.h"
#include "AbilityBase.h"
#include "AbilityComponent.generated.h"



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TESTZELCARGAMES_API UAbilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAbilityComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadOnly)
	AExtendedPlayerState* OwnerPlayerState;

	UPROPERTY(Replicated)
	TArray<UAbilityBase*> ActiveAbilities;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category= "Abilities")
	TArray<TSubclassOf<UAbilityBase>> AbilityClasses;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void InitializeAbilities(AExtendedPlayerState* ExtendedPlayerState);

	UFUNCTION(Server,Reliable, BlueprintCallable)
	void ServerActivateAbility(int32 Index);
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable)
	TArray<UAbilityBase*> GetActiveAbilities() const { return ActiveAbilities; };


};
