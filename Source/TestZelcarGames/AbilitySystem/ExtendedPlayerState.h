// Copyright (c) 2025, Lucas Villalva. All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "PlayerResources.h"
#include "GameFramework/PlayerState.h"
#include "ExtendedPlayerState.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnResourcesChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStateChanged);
/**
 * 
 */
UCLASS()
class TESTZELCARGAMES_API AExtendedPlayerState : public APlayerState
{
	GENERATED_BODY()

protected:

	UPROPERTY(Category="Stats", BlueprintReadOnly,ReplicatedUsing = OnRep_Resources)
	FPlayerResources Resources;

	UPROPERTY(Category="Stats", BlueprintReadOnly,ReplicatedUsing = OnRep_MaxResources)
	FPlayerResources MaxResources;
	
	UPROPERTY(Category="Status", BlueprintReadOnly,ReplicatedUsing=OnRep_Rooted)
	bool bIsRooted;

	UPROPERTY(Category="Status", BlueprintReadOnly,ReplicatedUsing=OnRep_InZone)
	bool bIsInZone;
	
	UFUNCTION()
	void OnRep_Resources();
	UFUNCTION()
	void OnRep_MaxResources();
	UFUNCTION()
	void OnRep_Rooted();
	UFUNCTION()
	void OnRep_InZone();

	void UpdateResources(const FPlayerResources& Values);
public:
	AExtendedPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable)
	void ModifyResourceValue(const FPlayerResources& Values);

	UFUNCTION(BlueprintCallable, Server, Reliable)
	void ConsumeResource(FPlayerResources res);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerSetRooted(bool NewRooted);

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerSetInZone(bool NewInZone);

	UFUNCTION(Category= "Stats", BlueprintCallable)
	FPlayerResources GetResourceValue() const { return Resources; }
	
	UFUNCTION(Category= "Stats", BlueprintCallable)
	FPlayerResources GetMaxResourceValue() const { return MaxResources; }
	
	UFUNCTION(Category= "Status", BlueprintPure, BlueprintCallable)
	FORCEINLINE bool GetIsRooted() const { return bIsRooted; }
	UFUNCTION(Category= "Status", BlueprintPure, BlueprintCallable)
	FORCEINLINE bool GetIsInZone() const { return bIsInZone; }
	
	UPROPERTY(BlueprintAssignable)
	FOnResourcesChanged OnResourcesChanged;

	UPROPERTY(BlueprintAssignable)
	FOnStateChanged OnStateChanged;
};