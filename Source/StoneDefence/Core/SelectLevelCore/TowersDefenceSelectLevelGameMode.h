// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "TowersDefenceSelectLevelGameMode.generated.h"

/**
 * 
 */
UCLASS()
class STONEDEFENCE_API ATowersDefenceSelectLevelGameMode : public AGameMode
{
	GENERATED_BODY()
	
public:

	ATowersDefenceSelectLevelGameMode();

	virtual void BeginPlay() override;
};
