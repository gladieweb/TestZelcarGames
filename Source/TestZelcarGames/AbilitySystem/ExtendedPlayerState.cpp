// Copyright (c) 2025, Lucas Villalva. All rights reserved

#include "ExtendedPlayerState.h"

#include "Iris/ReplicationState/ReplicationStateUtil.h"
#include "Net/UnrealNetwork.h"
#include "Misc/RuntimeErrors.h"



void AExtendedPlayerState::OnRep_Resources()
{
	UE_LOG(LogTemp, Log, TEXT("Resources changed"));
	OnResourcesChanged.Broadcast();
}

void AExtendedPlayerState::OnRep_MaxResources()
{
	UE_LOG(LogTemp, Log, TEXT("MaxResources changed"));
}

void AExtendedPlayerState::OnRep_Rooted()
{
	UE_LOG(LogTemp, Log, TEXT("Rooted changed to : %f"),bIsRooted? 1.0f : 0.0f);
	OnStateChanged.Broadcast();
}

void AExtendedPlayerState::OnRep_InZone()
{
	UE_LOG(LogTemp, Log, TEXT("InZone changed to : %f"),bIsInZone? 1.0f : 0.0f);
	OnStateChanged.Broadcast();
}

void AExtendedPlayerState::UpdateResources(const FPlayerResources& Values)
{
	UE_LOG(LogTemp, Log, TEXT("Old Resources modified %f + %f"), Values.Health, Values.Mana);
	FPlayerResources OldResources = Resources;
	
	Resources.Add(FPlayerResources(-Values.Health, -Values.Mana));
	Resources.Clamp(MaxResources);

	UE_LOG(LogTemp, Log, TEXT("New Resources modified %f + %f"), Resources.Health, Resources.Mana);
	MarkPackageDirty();
	OnRep_Resources();
	if (OldResources != Resources)
	{
		// Mark the actor as dirty to force replication
		
		// Force network update
		ForceNetUpdate();
	}
}

AExtendedPlayerState::AExtendedPlayerState()
{
	bReplicates = true;
	MaxResources = FPlayerResources(100, 100);
	Resources = FPlayerResources();
	Resources.Add(MaxResources);
	bIsRooted = false;
	bIsInZone = false;
}

void AExtendedPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AExtendedPlayerState, Resources);
	DOREPLIFETIME(AExtendedPlayerState, MaxResources);
	DOREPLIFETIME(AExtendedPlayerState, bIsRooted);
	DOREPLIFETIME(AExtendedPlayerState, bIsInZone);
}

void AExtendedPlayerState::ConsumeResource_Implementation(FPlayerResources res)
{
	UE_LOG(LogTemp, Warning, TEXT("Adding resources %f + %f"), res.Health, res.Mana);
	UpdateResources(res);
}

void AExtendedPlayerState::ModifyResourceValue_Implementation(const FPlayerResources& Values)
{
	UpdateResources(Values);
}

void AExtendedPlayerState::ServerSetRooted_Implementation(bool NewRooted)
{
	UE_LOG(LogTemp, Log, TEXT("Rooted call to : %f"),NewRooted? 1.0f : 0.0f);
	bIsRooted = NewRooted;
	
	if (HasAuthority())
	{
		OnRep_Rooted();
	}
}

void AExtendedPlayerState::ServerSetInZone_Implementation(bool NewInZone)
{
	bIsInZone = NewInZone;
	if (HasAuthority())
	{
		MarkPackageDirty();
		OnRep_InZone();
	}
}


