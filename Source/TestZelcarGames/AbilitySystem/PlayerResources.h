// Copyright (c) 2025, Lucas Villalva. All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "PlayerResources.generated.h"

USTRUCT(BlueprintType)
struct  TESTZELCARGAMES_API FPlayerResources
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Health = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Mana = 100;

	FPlayerResources()
	{
		this->Health = 0.0f;
		this->Mana = 0.0f;
	}

	FPlayerResources(float Health, float Mana)
	{
		this->Health = Health;
		this->Mana = Mana;
	}

	void Add(FPlayerResources Other)
	{
		Health += Other.Health;
		Mana += Other.Mana;
	}

	void Clamp(FPlayerResources MaxResources)
	{
		Health = FMath::Clamp(Health, 0.0f, MaxResources.Health);
		Mana = FMath::Clamp(Mana, 0.0f, MaxResources.Mana);
	}

	bool operator<(const FPlayerResources& Other) const
	{
		if (Health < Other.Health) return true;
		return Mana < Other.Mana;
	}

	bool operator>(const FPlayerResources& Other) const
	{
		if (Health > Other.Health) return true;
		return Mana > Other.Mana;
	}

	bool operator==(const FPlayerResources& Other) const
	{
		return FMath::IsNearlyEqual(Health, Other.Health) && FMath::IsNearlyEqual(Mana, Other.Mana);
	}

	bool operator!=(const FPlayerResources& Other) const
	{
		return !(*this == Other);
	}

	float GetResourceValue(FName ResourceName) const
	{
		if (ResourceName == "Health")
		{
			return Health;
		}
		else if (ResourceName == "Mana")
		{
			return Mana;
		}
		return 0.0f;
	}

	void ModifyResourceValue(FName ResourceName, float Value)
	{
		if (ResourceName == "Health")
		{
			Health += Value;
		}
		else if (ResourceName == "Mana")
		{
			Mana += Value;
		}
	}
};
